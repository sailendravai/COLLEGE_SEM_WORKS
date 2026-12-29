//  BANK CLI - Fully Enhanced & Synced with existing bank.db
#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>
#include <vector>
#include <ctime>
#include <random>
#include <algorithm>
#include <sqlite3.h>

// ---------------------------------------------
// Utility helpers
// ---------------------------------------------
static std::string currentTimestamp() {
    std::time_t t = std::time(nullptr);
    char buf[20];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&t));
    return buf;
}

static std::string generateAccountNumber() {
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(1000, 9999);
    return "NEW-SEC-" + std::to_string(dist(rng));
}

static void clearScreen() {
    std::cout << "\033[2J\033[H";
}

static void printSeparator(char c = '-', int w = 55) {
    std::cout << std::string(w, c) << "\n";
}

static void printHeader(const std::string& title) {
    printSeparator('=');
    int pad = (55 - (int)title.size()) / 2;
    std::cout << std::string(std::max(0, pad), ' ') << title << "\n";
    printSeparator('=');
}

static double getDoubleInput(const std::string& prompt) {
    double val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= 0) {
            std::cin.ignore();
            return val;
        }
        std::cout << "  [!] Invalid amount. Please enter a positive number.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

static std::string getLineInput(const std::string& prompt) {
    std::string val;
    std::cout << prompt;
    std::getline(std::cin, val);
    return val;
}

// ---------------------------------------------
// Database layer
// ---------------------------------------------
class Database {
    sqlite3* db = nullptr;

    void exec(const std::string& sql) {
        char* err = nullptr;
        if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &err) != SQLITE_OK) {
            std::string msg = err ? err : "unknown";
            sqlite3_free(err);
            throw std::runtime_error("DB error: " + msg);
        }
    }

public:
    Database(const std::string& path) {
        if (sqlite3_open(path.c_str(), &db) != SQLITE_OK)
            throw std::runtime_error("Cannot open database");
        exec("PRAGMA foreign_keys = ON;");
        createSchema();
    }

    ~Database() { if (db) sqlite3_close(db); }
    sqlite3* handle() { return db; }

    void createSchema() {
        exec(R"(
            CREATE TABLE IF NOT EXISTS accounts (
                acc_no TEXT PRIMARY KEY,
                name TEXT,
                mpin TEXT,
                balance REAL
            );
            CREATE TABLE IF NOT EXISTS transactions (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                account_number TEXT NOT NULL,
                type TEXT NOT NULL,
                amount REAL NOT NULL,
                balance_after REAL NOT NULL,
                description TEXT,
                timestamp TEXT NOT NULL,
                FOREIGN KEY(account_number) REFERENCES accounts(acc_no) ON DELETE CASCADE
            );
        )");
    }
};

struct AccountData {
    std::string acc_no;
    std::string name;
    std::string mpin;
    double balance;
};

// ---------------------------------------------
// Bank service
// ---------------------------------------------
class BankService {
    Database& db;

    void logTransaction(const std::string& accNum, const std::string& type, double amount, double balanceAfter, const std::string& desc) {
        std::string sql = "INSERT INTO transactions(account_number,type,amount,balance_after,description,timestamp) VALUES('" 
                          + accNum + "','" + type + "'," + std::to_string(amount) + "," + std::to_string(balanceAfter) + ",'" + desc + "','" + currentTimestamp() + "');";
        sqlite3_exec(db.handle(), sql.c_str(), nullptr, nullptr, nullptr);
    }

    bool setBalance(const std::string& accNum, double newBal) {
        std::string sql = "UPDATE accounts SET balance=" + std::to_string(newBal) + " WHERE acc_no='" + accNum + "';";
        return sqlite3_exec(db.handle(), sql.c_str(), nullptr, nullptr, nullptr) == SQLITE_OK;
    }

public:
    BankService(Database& db) : db(db) {}

    std::string createAccount(const std::string& name, const std::string& pin, double initialDeposit) {
        std::string accNum = generateAccountNumber();
        std::string sql = "INSERT INTO accounts(acc_no, name, mpin, balance) VALUES('" + accNum + "','" + name + "','" + pin + "'," + std::to_string(initialDeposit) + ");";
        
        if (sqlite3_exec(db.handle(), sql.c_str(), nullptr, nullptr, nullptr) != SQLITE_OK) {
            throw std::runtime_error("Could not create account.");
        }
        if (initialDeposit > 0) logTransaction(accNum, "DEPOSIT", initialDeposit, initialDeposit, "Initial deposit");
        return accNum;
    }

    bool login(const std::string& accNum, const std::string& pin, AccountData& out) {
        std::string sql = "SELECT acc_no, name, mpin, balance FROM accounts WHERE acc_no='" + accNum + "';";
        sqlite3_stmt* stmt;
        bool found = false;
        if (sqlite3_prepare_v2(db.handle(), sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                out.acc_no = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
                out.name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
                out.mpin = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
                out.balance = sqlite3_column_double(stmt, 3);
                found = true;
            }
            sqlite3_finalize(stmt);
        }
        return found && (out.mpin == pin);
    }

    double getBalance(const std::string& accNum) {
        double bal = -1;
        std::string sql = "SELECT balance FROM accounts WHERE acc_no='" + accNum + "';";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db.handle(), sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            if (sqlite3_step(stmt) == SQLITE_ROW) bal = sqlite3_column_double(stmt, 0);
            sqlite3_finalize(stmt);
        }
        return bal;
    }

    bool deposit(const std::string& accNum, double amount, const std::string& desc = "Deposit") {
        double bal = getBalance(accNum);
        if (bal < 0) return false;
        double newBal = bal + amount;
        if (!setBalance(accNum, newBal)) return false;
        logTransaction(accNum, "DEPOSIT", amount, newBal, desc);
        return true;
    }

    int withdraw(const std::string& accNum, double amount, const std::string& desc = "Withdrawal") {
        double bal = getBalance(accNum);
        if (bal < 0) return -1; // Error
        if (bal < amount) return 0; // Insufficient
        double newBal = bal - amount;
        if (!setBalance(accNum, newBal)) return -1;
        logTransaction(accNum, "WITHDRAWAL", amount, newBal, desc);
        return 1; // OK
    }

    int transfer(const std::string& fromAcc, const std::string& toAcc, double amount) {
        if (getBalance(toAcc) < 0) return -2; // Dest not found
        int wr = withdraw(fromAcc, amount, "Transfer to " + toAcc);
        if (wr != 1) return wr; 
        deposit(toAcc, amount, "Transfer from " + fromAcc);
        return 1;
    }

    struct TxRecord {
        int id; std::string type, desc, time; double amt, bal;
    };

    std::vector<TxRecord> getHistory(const std::string& accNum) {
        std::vector<TxRecord> recs;
        std::string sql = "SELECT id, type, amount, balance_after, description, timestamp FROM transactions WHERE account_number='" + accNum + "' ORDER BY id DESC LIMIT 10;";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db.handle(), sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                recs.push_back({
                    sqlite3_column_int(stmt, 0),
                    reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)),
                    reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)),
                    reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)),
                    sqlite3_column_double(stmt, 2),
                    sqlite3_column_double(stmt, 3)
                });
            }
            sqlite3_finalize(stmt);
        }
        return recs;
    }

    void getMiniStatement(const std::string& accNum, double& in, double& out, int& cnt) {
        std::string sql = "SELECT COUNT(*), SUM(CASE WHEN type='DEPOSIT' THEN amount ELSE 0 END), SUM(CASE WHEN type='WITHDRAWAL' OR type='TRANSFER_OUT' THEN amount ELSE 0 END) FROM transactions WHERE account_number='" + accNum + "';";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db.handle(), sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                cnt = sqlite3_column_int(stmt, 0);
                in = sqlite3_column_double(stmt, 1);
                out = sqlite3_column_double(stmt, 2);
            }
            sqlite3_finalize(stmt);
        }
    }

    bool changePin(const std::string& accNum, const std::string& newPin) {
        std::string sql = "UPDATE accounts SET mpin='" + newPin + "' WHERE acc_no='" + accNum + "';";
        return sqlite3_exec(db.handle(), sql.c_str(), nullptr, nullptr, nullptr) == SQLITE_OK;
    }

    bool closeAccount(const std::string& accNum) {
        std::string sql = "DELETE FROM accounts WHERE acc_no='" + accNum + "';";
        return sqlite3_exec(db.handle(), sql.c_str(), nullptr, nullptr, nullptr) == SQLITE_OK;
    }
};

// ---------------------------------------------
// Session / CLI
// ---------------------------------------------
class BankCLI {
    BankService& svc;
    AccountData session;

    void mainMenu() {
        while (true) {
            clearScreen();
            printHeader("ACCOUNT DASHBOARD");
            std::cout << "  Holder : " << session.name << "\n";
            std::cout << "  ID     : " << session.acc_no << "\n";
            std::cout << "  Balance: $" << std::fixed << std::setprecision(2) << svc.getBalance(session.acc_no) << "\n";
            printSeparator();
            std::cout << "  1) Deposit\n  2) Withdraw\n  3) Transfer\n  4) History\n  5) Mini Statement\n  6) Change PIN\n  7) Close Account\n  8) Logout\n  Choice: ";
            
            std::string opt; std::getline(std::cin, opt);
            std::cout << "\n";

            if (opt == "1") {
                double amt = getDoubleInput("  Amount to deposit: $");
                if (svc.deposit(session.acc_no, amt)) std::cout << "  [?] Success.\n";
                else std::cout << "  [!] Failed.\n";
            } 
            else if (opt == "2") {
                double amt = getDoubleInput("  Amount to withdraw: $");
                int res = svc.withdraw(session.acc_no, amt);
                if (res == 1) std::cout << "  [?] Success.\n";
                else if (res == 0) std::cout << "  [!] Insufficient funds.\n";
                else std::cout << "  [!] Failed.\n";
            }
            else if (opt == "3") {
                std::string to = getLineInput("  Destination Account: ");
                double amt = getDoubleInput("  Amount: $");
                int res = svc.transfer(session.acc_no, to, amt);
                if (res == 1) std::cout << "  [?] Transferred successfully.\n";
                else if (res == 0) std::cout << "  [!] Insufficient funds.\n";
                else if (res == -2) std::cout << "  [!] Destination not found.\n";
                else std::cout << "  [!] Transfer failed.\n";
            }
            else if (opt == "4") {
                printHeader("HISTORY");
                auto recs = svc.getHistory(session.acc_no);
                if (recs.empty()) std::cout << "  No transactions yet.\n";
                for (auto& r : recs) {
                    std::cout << "  " << std::left << std::setw(10) << r.type << " | $" 
                              << std::setw(8) << r.amt << " | Bal: $" << r.bal << "\n";
                }
            }
            else if (opt == "5") {
                printHeader("MINI STATEMENT");
                double in = 0, out = 0; int cnt = 0;
                svc.getMiniStatement(session.acc_no, in, out, cnt);
                std::cout << "  Total Txs: " << cnt << "\n  Credits: $" << in << "\n  Debits: $" << out << "\n";
            }
            else if (opt == "6") {
                std::string old = getLineInput("  Current PIN: ");
                if (old != session.mpin) std::cout << "  [!] Incorrect PIN.\n";
                else {
                    std::string n1 = getLineInput("  New PIN: ");
                    std::string n2 = getLineInput("  Confirm: ");
                    if (n1 == n2 && n1.length() >= 4) {
                        svc.changePin(session.acc_no, n1);
                        session.mpin = n1;
                        std::cout << "  [?] PIN updated.\n";
                    } else std::cout << "  [!] PINs don't match or too short.\n";
                }
            }
            else if (opt == "7") {
                if (svc.getBalance(session.acc_no) > 0) {
                    std::cout << "  [!] Withdraw balance first.\n";
                } else {
                    std::string c = getLineInput("  Type CONFIRM to close: ");
                    if (c == "CONFIRM" && svc.closeAccount(session.acc_no)) {
                        std::cout << "  [?] Account Closed.\n"; return;
                    }
                }
            }
            else if (opt == "8") return;

            std::cout << "\n  Press Enter..."; std::cin.ignore(10000, '\n');
        }
    }

public:
    BankCLI(BankService& svc) : svc(svc) {}

    void run() {
        while (true) {
            clearScreen();
            printHeader("NATIONAL BANK OF C++");
            std::cout << "  1) Login\n  2) Create Account\n  3) Exit\n";
            printSeparator();
            std::string c = getLineInput("  Choice: ");

            if (c == "1") {
                std::string acc = getLineInput("  Account Number: ");
                std::string pin = getLineInput("  PIN: ");
                if (svc.login(acc, pin, session)) mainMenu();
                else { std::cout << "  [!] Invalid credentials.\n  Press Enter..."; std::cin.get(); }
            } 
            else if (c == "2") {
                std::string name = getLineInput("  Full Name: ");
                std::string pin = getLineInput("  4-Digit PIN: ");
                double dep = getDoubleInput("  Initial Deposit: $");
                std::string newID = svc.createAccount(name, pin, dep);
                std::cout << "\n  [?] Success! Account ID: " << newID << "\n  Press Enter...";
                std::cin.get();
            }
            else if (c == "3") break;
        }
    }
};

int main() {
    try {
        Database db("bank.db");
        BankService svc(db);
        BankCLI cli(svc);
        cli.run();
    } catch (std::exception& e) {
        std::cerr << "Fatal Error: " << e.what() << "\n";
    }
    return 0;
}
