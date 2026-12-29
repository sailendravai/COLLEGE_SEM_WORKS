# Semester 2: Banking Management System

This folder contains a C++ command-line banking application that uses SQLite for account and transaction storage.

## Files

- `bank.cpp` — source code for account creation and PIN login, deposits, withdrawals, transfers, transaction history, mini statements, PIN changes, and account closure.
- `bank.db` — SQLite database used by the application. It contains account records; do not publish or share it publicly. Replace it with an empty or sanitized database before sharing this repository.
- `bank` — prebuilt Linux x86-64 executable. It may not run on other operating systems or processor architectures.

## Build and run

From this folder, build with a C++17 compiler and SQLite development library:

```sh
g++ -std=c++17 bank.cpp -o bank -lsqlite3
./bank
```

The program opens `bank.db` in its current working directory and creates its tables if needed.