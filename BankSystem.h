#ifndef BANKSYSTEM_H
#define BANKSYSTEM_H

#include <vector>
#include <unordered_map>
#include <string>
#include "Account.h"
#include "Transaction.h"

class BankSystem {
private:
    std::vector<Account*> accounts;
    std::unordered_map<int, Account*> accountMap;
    
    const std::string accountsFile;
    const std::string transactionsFile;

    // Helper functions
    Account* findAccount(int accNum) const;
    bool authenticate(Account* acc) const;
    std::string getCurrentDateTime() const;
    void cleanup();
    void rebuildMap();

    // Input Validation Helpers
    int getValidIntInput(const std::string& prompt) const;
    double getValidDoubleInput(const std::string& prompt) const;
    std::string getValidStringInput(const std::string& prompt) const;
    std::string getValidPinInput(const std::string& prompt) const;

public:
    BankSystem(const std::string& accFile = "accounts.txt", const std::string& transFile = "transactions.txt");
    ~BankSystem();

    void run();
    void showMenu() const;
    void createAccount();
    void depositMoney();
    void withdrawMoney();
    void checkBalance();
    void displayAccountDetails();
    void showTransactionHistory();
    void deleteAccount();
    void saveAll();
};

#endif // BANKSYSTEM_H
