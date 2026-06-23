#include "BankSystem.h"
#include "FileManager.h"
#include "SavingsAccount.h"
#include "CurrentAccount.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>

BankSystem::BankSystem(const std::string& accFile, const std::string& transFile)
    : accountsFile(accFile), transactionsFile(transFile) {
    accounts = FileManager::loadAccounts(accountsFile);
    rebuildMap();
}

BankSystem::~BankSystem() {
    saveAll();
    cleanup();
}

void BankSystem::cleanup() {
    for (auto* acc : accounts) {
        delete acc;
    }
    accounts.clear();
    accountMap.clear();
}

void BankSystem::rebuildMap() {
    accountMap.clear();
    for (auto* acc : accounts) {
        if (acc) {
            accountMap[acc->getAccountNumber()] = acc;
        }
    }
}

Account* BankSystem::findAccount(int accNum) const {
    auto it = accountMap.find(accNum);
    if (it != accountMap.end()) {
        return it->second;
    }
    return nullptr;
}

bool BankSystem::authenticate(Account* acc) const {
    if (!acc) return false;
    
    for (int attempt = 1; attempt <= 3; ++attempt) {
        std::string enteredPin = getValidPinInput("Enter 4-digit PIN: ");
        if (enteredPin == acc->getPin()) {
            return true;
        }
        std::cout << "Incorrect PIN. (Attempt " << attempt << "/3)\n";
    }
    std::cout << "Authentication failed. Access denied.\n";
    return false;
}

std::string BankSystem::getCurrentDateTime() const {
    std::time_t t = std::time(nullptr);
    std::tm* now = std::localtime(&t);
    if (!now) return "2026-06-23_13:00"; // fallback
    
    std::stringstream ss;
    ss << std::setfill('0')
       << (now->tm_year + 1900) << "-"
       << std::setw(2) << (now->tm_mon + 1) << "-"
       << std::setw(2) << now->tm_mday << "_"
       << std::setw(2) << now->tm_hour << ":"
       << std::setw(2) << now->tm_min;
    return ss.str();
}

int BankSystem::getValidIntInput(const std::string& prompt) const {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) {
            std::cin.ignore(10000, '\n'); // clear newline
            return val;
        }
        if (std::cin.eof()) {
            throw std::runtime_error("Input stream closed (EOF).");
        }
        std::cout << "Invalid input. Please enter a valid integer.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

double BankSystem::getValidDoubleInput(const std::string& prompt) const {
    double val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) {
            std::cin.ignore(10000, '\n');
            return val;
        }
        if (std::cin.eof()) {
            throw std::runtime_error("Input stream closed (EOF).");
        }
        std::cout << "Invalid input. Please enter a valid decimal number.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

std::string BankSystem::getValidStringInput(const std::string& prompt) const {
    std::string val;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, val)) {
            if (std::cin.eof()) {
                throw std::runtime_error("Input stream closed (EOF).");
            }
        }
        if (!val.empty() && val.back() == '\r') {
            val.pop_back();
        }
        if (!val.empty()) {
            return val;
        }
        std::cout << "Input cannot be empty. Please try again.\n";
    }
}

std::string BankSystem::getValidPinInput(const std::string& prompt) const {
    std::string pin;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, pin)) {
            if (std::cin.eof()) {
                throw std::runtime_error("Input stream closed (EOF).");
            }
        }
        if (!pin.empty() && pin.back() == '\r') {
            pin.pop_back();
        }
        if (pin.length() == 4) {
            bool allDigits = true;
            for (char c : pin) {
                if (!isdigit(c)) {
                    allDigits = false;
                    break;
                }
            }
            if (allDigits) {
                return pin;
            }
        }
        std::cout << "Invalid PIN. Must be exactly 4 numeric digits.\n";
    }
}

void BankSystem::createAccount() {
    std::cout << "\n--- Create New Account ---\n";
    int accNum = getValidIntInput("Enter unique account number: ");
    if (accNum <= 0) {
        std::cout << "Account number must be positive.\n";
        return;
    }
    if (findAccount(accNum) != nullptr) {
        std::cout << "Error: Account number " << accNum << " already exists!\n";
        return;
    }

    std::string name = getValidStringInput("Enter holder name: ");
    
    std::cout << "Select Account Type:\n1. Savings Account\n2. Current Account\n";
    int typeChoice = getValidIntInput("Enter choice (1-2): ");
    
    double initialBal = 0.0;
    Account* newAcc = nullptr;
    
    if (typeChoice == 1) {
        std::cout << "Note: Savings account requires a minimum balance of $" 
                  << SavingsAccount::MINIMUM_BALANCE << "\n";
        while (true) {
            initialBal = getValidDoubleInput("Enter initial balance: ");
            if (initialBal >= SavingsAccount::MINIMUM_BALANCE) break;
            std::cout << "Initial balance must be at least $" 
                      << SavingsAccount::MINIMUM_BALANCE << "\n";
        }
        std::string pin = getValidPinInput("Set 4-digit PIN: ");
        newAcc = new SavingsAccount(accNum, name, initialBal, pin);
    } else if (typeChoice == 2) {
        std::cout << "Note: Current account requires a minimum balance of $" 
                  << CurrentAccount::MINIMUM_BALANCE << "\n";
        while (true) {
            initialBal = getValidDoubleInput("Enter initial balance: ");
            if (initialBal >= CurrentAccount::MINIMUM_BALANCE) break;
            std::cout << "Initial balance must be at least $" 
                      << CurrentAccount::MINIMUM_BALANCE << "\n";
        }
        std::string pin = getValidPinInput("Set 4-digit PIN: ");
        newAcc = new CurrentAccount(accNum, name, initialBal, pin);
    } else {
        std::cout << "Invalid account type selection. Aborting.\n";
        return;
    }

    if (newAcc) {
        accounts.push_back(newAcc);
        accountMap[accNum] = newAcc;
        saveAll();
        std::cout << "Account created successfully!\n";
    }
}

void BankSystem::depositMoney() {
    std::cout << "\n--- Deposit Money ---\n";
    int accNum = getValidIntInput("Enter account number: ");
    Account* acc = findAccount(accNum);
    if (!acc) {
        std::cout << "Account not found.\n";
        return;
    }

    if (!authenticate(acc)) return;

    double amount = getValidDoubleInput("Enter deposit amount: ");
    if (amount <= 0) {
        std::cout << "Deposit amount must be greater than zero.\n";
        return;
    }

    acc->deposit(amount);
    saveAll();

    // Create transaction log
    Transaction trans(accNum, "Deposit", amount, getCurrentDateTime());
    FileManager::saveTransaction(trans, transactionsFile);

    std::cout << "Deposit successful! New balance: $" 
              << std::fixed << std::setprecision(2) << acc->getBalance() << "\n";
}

void BankSystem::withdrawMoney() {
    std::cout << "\n--- Withdraw Money ---\n";
    int accNum = getValidIntInput("Enter account number: ");
    Account* acc = findAccount(accNum);
    if (!acc) {
        std::cout << "Account not found.\n";
        return;
    }

    if (!authenticate(acc)) return;

    double amount = getValidDoubleInput("Enter withdrawal amount: ");
    if (amount <= 0) {
        std::cout << "Withdrawal amount must be greater than zero.\n";
        return;
    }

    if (acc->withdraw(amount)) {
        saveAll();
        Transaction trans(accNum, "Withdraw", amount, getCurrentDateTime());
        FileManager::saveTransaction(trans, transactionsFile);
        std::cout << "Withdrawal successful! New balance: $" 
                  << std::fixed << std::setprecision(2) << acc->getBalance() << "\n";
    } else {
        std::cout << "Withdrawal rejected. Either amount exceeds allowed balance, "
                  << "or violates minimum balance rules.\n";
    }
}

void BankSystem::checkBalance() {
    std::cout << "\n--- Check Balance ---\n";
    int accNum = getValidIntInput("Enter account number: ");
    Account* acc = findAccount(accNum);
    if (!acc) {
        std::cout << "Account not found.\n";
        return;
    }

    if (!authenticate(acc)) return;

    std::cout << "Current Balance: $" 
              << std::fixed << std::setprecision(2) << acc->getBalance() << "\n";
}

void BankSystem::displayAccountDetails() {
    std::cout << "\n--- Account Details ---\n";
    int accNum = getValidIntInput("Enter account number: ");
    Account* acc = findAccount(accNum);
    if (!acc) {
        std::cout << "Account not found.\n";
        return;
    }

    if (!authenticate(acc)) return;

    std::cout << "\n----------------------------------------------\n";
    acc->display();
    std::cout << "----------------------------------------------\n";
}

void BankSystem::showTransactionHistory() {
    std::cout << "\n--- Transaction History ---\n";
    int accNum = getValidIntInput("Enter account number: ");
    Account* acc = findAccount(accNum);
    if (!acc) {
        std::cout << "Account not found.\n";
        return;
    }

    if (!authenticate(acc)) return;

    std::vector<Transaction> allTrans = FileManager::loadTransactions(transactionsFile);
    bool found = false;
    std::cout << "\nTransaction History for Account " << accNum << ":\n";
    std::cout << "----------------------------------------------\n";
    for (const auto& trans : allTrans) {
        if (trans.getAccountNumber() == accNum) {
            trans.display();
            found = true;
        }
    }
    if (!found) {
        std::cout << "No transactions recorded for this account.\n";
    }
    std::cout << "----------------------------------------------\n";
}

void BankSystem::deleteAccount() {
    std::cout << "\n--- Close / Delete Account ---\n";
    int accNum = getValidIntInput("Enter account number: ");
    Account* acc = findAccount(accNum);
    if (!acc) {
        std::cout << "Account not found.\n";
        return;
    }

    if (!authenticate(acc)) return;

    std::cout << "Are you sure you want to CLOSE this account? (y/n): ";
    std::string confirm;
    std::getline(std::cin, confirm);
    if (confirm == "y" || confirm == "Y") {
        // Find in vector and remove
        for (auto it = accounts.begin(); it != accounts.end(); ++it) {
            if ((*it)->getAccountNumber() == accNum) {
                delete *it;
                accounts.erase(it);
                break;
            }
        }
        // Rebuild map to remove entry
        rebuildMap();
        saveAll();
        std::cout << "Account deleted successfully.\n";
    } else {
        std::cout << "Account deletion cancelled.\n";
    }
}

void BankSystem::saveAll() {
    FileManager::saveAccounts(accounts, accountsFile);
}

void BankSystem::run() {
    int choice = 0;
    do {
        showMenu();
        choice = getValidIntInput("Enter your choice: ");
        switch (choice) {
            case 1: createAccount(); break;
            case 2: depositMoney(); break;
            case 3: withdrawMoney(); break;
            case 4: checkBalance(); break;
            case 5: displayAccountDetails(); break;
            case 6: showTransactionHistory(); break;
            case 7: deleteAccount(); break;
            case 8: 
                std::cout << "Saving records... Goodbye!\n";
                saveAll();
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 8);
}

void BankSystem::showMenu() const {
    std::cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
    std::cout << "1. Create Account\n";
    std::cout << "2. Deposit Money\n";
    std::cout << "3. Withdraw Money\n";
    std::cout << "4. Check Balance\n";
    std::cout << "5. Display Account Details\n";
    std::cout << "6. Transaction History\n";
    std::cout << "7. Delete Account\n";
    std::cout << "8. Exit\n";
    std::cout << "==================================\n";
}
