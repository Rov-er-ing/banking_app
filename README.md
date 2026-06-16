# 🏦 Tasin Coder Bank of India

> A C++ console-based banking system demonstrating Object-Oriented Programming principles — polymorphism, inheritance, and file-based persistent storage.

![Architecture](banking_system_flow.png)

---

## Table of Contents

- [Overview](https://claude.ai/chat/5f1e9280-a565-4df4-84fe-8349a549e768#overview)
- [Features](https://claude.ai/chat/5f1e9280-a565-4df4-84fe-8349a549e768#features)
- [Tech Stack](https://claude.ai/chat/5f1e9280-a565-4df4-84fe-8349a549e768#tech-stack)
- [Project Structure](https://claude.ai/chat/5f1e9280-a565-4df4-84fe-8349a549e768#project-structure)
- [Getting Started](https://claude.ai/chat/5f1e9280-a565-4df4-84fe-8349a549e768#getting-started)
- [Usage Guide](https://claude.ai/chat/5f1e9280-a565-4df4-84fe-8349a549e768#usage-guide)
- [OOP Design](https://claude.ai/chat/5f1e9280-a565-4df4-84fe-8349a549e768#oop-design)
- [File Storage Format](https://claude.ai/chat/5f1e9280-a565-4df4-84fe-8349a549e768#file-storage-format)
- [Known Limitations & Improvements](https://claude.ai/chat/5f1e9280-a565-4df4-84fe-8349a549e768#known-limitations--improvements)
- [License](https://claude.ai/chat/LICENSE)

---

## Overview

**Tasin Coder Bank of India** is a terminal-based banking application written in C++. It simulates core banking operations such as account creation, authentication, deposits, withdrawals, balance enquiry, and transaction history — all persisted to flat files on disk.

The project was built to showcase fundamental C++ OOP concepts:

- Abstract base class with pure virtual functions (`Account`)
- Runtime polymorphism via virtual dispatch
- Dynamic memory allocation with base class pointer
- File I/O for persistent data storage

---

## Features

| Feature | Description |
|---|---|
| Account Creation | Generates a unique account number using a bank-wide counter stored in `state-bank-of-india.txt` |
| Secure Login | Password-based authentication matched against stored credentials |
| Deposit | Credits funds to the account and logs the transaction |
| Withdraw | Debits funds with balance validation and transaction logging |
| Balance Check | Displays the current account balance |
| Account Details | Shows full profile: name, account number, Aadhaar, email, phone |
| Transaction History | Lists all deposits and withdrawals since account creation |
| Coloured Output | ANSI escape codes for green/blue/yellow/magenta highlights in supported terminals |

---

## Tech Stack

- **Language:** C++17
- **I/O:** Standard file streams (`fstream`, `ifstream`, `ofstream`)
- **Terminal Colors:** ANSI escape codes
- **Build:** Any C++ compiler — `g++`, `clang++`, or MSVC

---

## Project Structure

```
banking-system/
├── main.cpp                    # Entry point + all class definitions
├── state-bank-of-india.txt     # Auto-generated: stores the last account number seed
└── <account>.txt               # Auto-generated per account (e.g. sbi1005105.txt)
```

Data files are created automatically at runtime. No manual setup required.

---

## Getting Started

### Prerequisites

- A C++17-compatible compiler
- A POSIX or Windows terminal (ANSI colours work on Linux/macOS natively; on Windows, use Windows Terminal or enable VT100 mode)

### Compile

```bash
g++ -std=c++17 -o bank main.cpp
```

Or with clang:

```bash
clang++ -std=c++17 -o bank main.cpp
```

### Run

```bash
./bank        # Linux / macOS
bank.exe      # Windows
```

---

## Usage Guide

### Main Menu

```
Welcome to Tasin Coder Bank Of India
--------------------------------------
1. Create Account
2. Login
3. Exit
```

### Creating an Account

When you choose **Create Account**, you will be prompted for:

- Full name
- Email address
- Phone number
- Aadhaar number
- Password

The system will auto-assign a unique account number in the format:

```
sbi1005105
```

A minimum opening balance of **₹500.00** is set automatically.

### Logging In

Enter your account number and password. On successful authentication, you are taken to the account menu:

```
1. Deposit money
2. Withdraw money
3. Check balance
4. Account details
5. All transaction history
6. Logout
```

---

## OOP Design

### Class Hierarchy

```
Account  (abstract base class)
│
└── bankAccount  (concrete implementation)
```

### `Account` — Abstract Base Class

Defines the interface that all bank account types must implement via **pure virtual functions**:

```cpp
class Account {
protected:
    string bankName, accountHolderName, accountNumber, ...;
    double balance;
    vector<string> transactionHistory;
public:
    virtual void createAccount()      = 0;
    virtual void loginBankAccount()   = 0;
    virtual void depositeMoney()      = 0;
    virtual void withdrawMoney()      = 0;
    virtual void checkBalance() const = 0;
    virtual void accountDetails() const = 0;
    virtual void alltansactionHistory() const = 0;
    virtual void savefile() const     = 0;
    virtual void loadformfile()       = 0;
    virtual void mainmenu()           = 0;
};
```

### `bankAccount` — Concrete Class

Implements all virtual methods. Key behaviours:

- `savefile()` serialises all fields and transaction history to `.txt`
- `loadformfile()` deserialises from that file on login
- `mainmenu()` runs a `do-while` loop for post-login operations

### Runtime Polymorphism

In `main()`, a `bankAccount` object is created and referenced through a base class pointer:

```cpp
Account* account = new bankAccount();
account->createAccount();
account->loginBankAccount();
delete account;
```

---

## File Storage Format

Each account is stored as a plain-text file named after its account number. Example: `sbi1005105.txt`

```
Alice Johnson
sbi1005105
mySecurePass
alice@example.com
1234 5678 9012
9876543210
3200.0
deposite:500.000000
deposite:1500.000000
withdraw :800.000000
deposite:2000.000000
```

Lines 1–7 are fixed fields (name, account number, password, email, Aadhaar, phone, balance). Every subsequent line is a transaction entry.

The global counter file `state-bank-of-india.txt` holds a single integer that is incremented each time a new account is created.

---

## Known Limitations & Improvements

| Area | Current Behaviour | Recommended Improvement |
|---|---|---|
| **Security** | Passwords stored in plain text | Hash passwords with bcrypt or SHA-256 |
| **Cross-platform** | Uses `system("cls")` — Windows only | Replace with `std::system("clear")` on Linux or use a terminal library like `ncurses` |
| **Concurrency** | No file locking — race conditions possible | Use `flock()` or a proper database |
| **Data storage** | Flat text files | SQLite or structured binary format |
| **Input validation** | Partial — only numeric input is checked | Validate email, Aadhaar format, phone length |
| **Account number** | Counter file can go missing silently | Initialise from a default if missing (already handled as `accountNo = 105`) |
| **Transaction log** | Entries stored with raw `to_string()` (trailing zeros) | Format amounts with `setprecision` |
| **Password masking** | Password echoes to the terminal | Use `termios` (Linux) or `SetConsoleMode` (Windows) to mask input |

---

## License

This project is open source and available under the [MIT License](https://claude.ai/chat/LICENSE).

---

*Built with C++ as a demonstration of OOP fundamentals — abstract classes, virtual dispatch, and file-based persistence.*
