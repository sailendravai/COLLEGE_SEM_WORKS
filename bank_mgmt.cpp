//BANK CLI
#include <iostream>
#include <string>
#include <cmath>
#include <limits>

class Account {
public:
    double bal;
    double prevTrans;
    std::string customerName;
    std::string customerId;

    Account(std::string customerName, std::string customerId) {
        this->customerName = customerName;
        this->customerId = customerId;
        // In Java, double fields are initialized to 0.0 by default.
        // In C++, we must initialize them explicitly.
        this->bal = 0.0;
        this->prevTrans = 0.0;
    }

    void deposit(double amount) {
        if (amount != 0) {
            bal += amount;
            prevTrans = amount;
        }
    }

    void withdraw(double amt) {
        if (amt != 0 && bal >= amt) {
            bal -= amt;
            prevTrans = -amt;
        }
        else if (bal < amt) {
            std::cout << "Bank balance insufficient" << std::endl;
        }
    }

    void getPreviousTrans() {
        if (prevTrans > 0) {
            std::cout << "Deposited: " << prevTrans << std::endl;
        }
        else if (prevTrans < 0) {
            std::cout << "Withdrawn: " << std::abs(prevTrans) << std::endl;
        }
        else {
            std::cout << "No transaction occured" << std::endl;
        }
    }

    void menu() {
        char option;
        // In C++, we use std::cin instead of creating a new Scanner object
        std::cout << "Welcome " << customerName << std::endl;
        std::cout << "Your ID:" << customerId << std::endl;
        std::cout << "\n" << std::endl;
        std::cout << "a) Check Balance" << std::endl;
        std::cout << "b) Deposit Amount" << std::endl;
        std::cout << "c) Withdraw Amount" << std::endl;
        std::cout << "d) Previous Transaction" << std::endl;
        std::cout << "e) Exit" << std::endl;

        do {
            std::cout << "********************************************" << std::endl;
            std::cout << "Choose an option" << std::endl;
            
            // Reading a single character
            std::cin >> option;
            std::cout << "\n" << std::endl;

            switch (option) {
            case 'a':
                std::cout << "......................" << std::endl;
                std::cout << "Balance =" << bal << std::endl;
                std::cout << "......................" << std::endl;
                std::cout << "\n" << std::endl;
                break;
            case 'b':
                std::cout << "......................" << std::endl;
                std::cout << "Enter a amount to deposit :" << std::endl;
                std::cout << "......................" << std::endl;
                double amt;
                std::cin >> amt;
                deposit(amt);
                std::cout << "\n" << std::endl;
                break;
            case 'c':
                std::cout << "......................" << std::endl;
                std::cout << "Enter a amount to Withdraw :" << std::endl;
                std::cout << "......................" << std::endl;
                double amtW;
                std::cin >> amtW;
                withdraw(amtW);
                std::cout << "\n" << std::endl;
                break;
            case 'd':
                std::cout << "......................" << std::endl;
                std::cout << "Previous Transaction:" << std::endl;
                getPreviousTrans();
                std::cout << "......................" << std::endl;
                std::cout << "\n" << std::endl;
                break;

            case 'e':
                std::cout << "......................" << std::endl;
                break;
            default:
                std::cout << "Choose a correct option to proceed" << std::endl;
                break;
            }

        } while (option != 'e');

        std::cout << "Thank you for using our banking services" << std::endl;
    }
};

int main() {
    // In C++, we use std::cin and std::cout for console I/O
    std::cout << "Enter your 'Name' and 'CustomerId' to access your Bank account:" << std::endl;

    std::string name;
    std::string customerId;

    // Use getline to read the full line as sc.nextLine() does in Java
    std::getline(std::cin, name);
    std::getline(std::cin, customerId);

    Account obj1(name, customerId);
    obj1.menu();

    return 0;
}
