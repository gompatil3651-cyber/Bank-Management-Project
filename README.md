# Bank Management System

A modular console-based **Bank Management System** developed in **C++** implementing Object-Oriented Programming (OOP) principles, Data Structures & Algorithms (DSA), and File Handling for persistence.

## Features

1. **Account Creation**:
   - Create **Savings** or **Current** accounts.
   - Saves Account Number, Holder Name, Account Type, Initial Balance, and 4-digit PIN.
   - Enforces unique account numbers (using an memory index lookup).
   - Enforces a minimum balance requirement of **$1000** for Savings accounts and **$500** for Current accounts.
2. **Deposit & Withdrawal**:
   - Update account balance on deposits/withdrawals.
   - Savings accounts restrict withdrawals if the remaining balance falls below **$1000**.
   - Current accounts restrict withdrawals if the remaining balance falls below **$500**.
   - Validation against negative amounts or insufficient funds.
3. **Authentication**:
   - PIN verification required for sensitive actions (Deposit, Withdrawal, Balance Inquiry, Details, and Deletion) with a 3-attempt limit.
4. **Data Persistence**:
   - Save account records to `accounts.txt` upon execution updates and termination.
   - Re-loads accounts from `accounts.txt` at startup.
   - Multi-word names (e.g. `Om Patil`) are correctly persisted and parsed from files.
5. **Transaction Tracking**:
   - Details of each financial action are logged dynamically with a timestamp (format: `YYYY-MM-DD_HH:MM`) to `transactions.txt`.
   - View transaction history for any authenticated account.
6. **Account Deletion**:
   - Deletes/closes an account, cleaning it from the registry and files.
7. **DSA Optimizations**:
   - In-memory listing using dynamic `std::vector<Account*>`.
   - Fast $O(1)$ lookup using `std::unordered_map<int, Account*>` mapping account numbers to pointers.

---

## File Structure

```
BankManagementSystem/
├── main.cpp                - App entry point, runs main system loop
├── Account.h / .cpp        - Abstract base class representing generic bank account
├── SavingsAccount.h/.cpp   - Derived class for Savings accounts (minimum balance rule)
├── CurrentAccount.h/.cpp   - Derived class for Current accounts (normal withdrawal limit)
├── Transaction.h / .cpp    - Represents transaction record (Deposit/Withdraw logs)
├── FileManager.h / .cpp    - Handles all file persistence operations
├── BankSystem.h / .cpp     - Core controller class managing operations and UI
├── accounts.txt            - Saved account records
└── transactions.txt        - Saved transaction logs
```

---

## Compilation

You can compile the system using any standard C++17 compiler (e.g., `g++` on Windows/MSYS2, macOS, or Linux).

Run the following command in your terminal inside the project directory:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp Account.cpp SavingsAccount.cpp CurrentAccount.cpp Transaction.cpp FileManager.cpp BankSystem.cpp -o BankSystem.exe
```

---

## Execution

After compiling successfully, execute the binary:

### On Windows Command Prompt / PowerShell:
```cmd
.\BankSystem.exe
```

### On Linux / macOS Terminal:
```bash
./BankSystem.exe
```

---

## Menu Interface Preview

When running, you will interact with the following menu:

```
===== BANK MANAGEMENT SYSTEM =====
1. Create Account
2. Deposit Money
3. Withdraw Money
4. Check Balance
5. Display Account Details
6. Transaction History
7. Delete Account
8. Exit
==================================
Enter your choice:
```

---

## Persistent Storage Formats

### 1. `accounts.txt`
Stored as:
```text
S 1001 Om Patil 1500.00 1234
```
* **Fields**: `[Type Code] [AccountNumber] [HolderName] [Balance] [PIN]`
* **Type Code**: `S` (Savings) or `C` (Current)

### 2. `transactions.txt`
Stored as:
```text
1001 Deposit 1000.00 2026-06-23_13:38
1001 Withdraw 1500.00 2026-06-23_13:38
```
* **Fields**: `[AccountNumber] [TransactionType] [Amount] [Timestamp]`
