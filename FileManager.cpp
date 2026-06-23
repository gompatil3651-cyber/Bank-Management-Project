#include "FileManager.h"
#include "SavingsAccount.h"
#include "CurrentAccount.h"
#include <fstream>
#include <sstream>
#include <iostream>

void FileManager::saveAccounts(const std::vector<Account*>& accounts, const std::string& filename) {
    std::ofstream outFile(filename);
    if (!outFile) {
        std::cerr << "Error: Could not open accounts file for writing: " << filename << "\n";
        return;
    }

    for (const auto* acc : accounts) {
        if (acc) {
            std::string typeCode = (acc->getAccountType() == "Savings") ? "S" : "C";
            outFile << typeCode << " "
                    << acc->getAccountNumber() << " "
                    << acc->getHolderName() << " "
                    << acc->getBalance() << " "
                    << acc->getPin() << "\n";
        }
    }
}

std::vector<Account*> FileManager::loadAccounts(const std::string& filename) {
    std::vector<Account*> accounts;
    std::ifstream inFile(filename);
    if (!inFile) {
        // Return empty list if file doesn't exist yet
        return accounts;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;

        std::vector<std::string> tokens;
        std::string token;
        std::stringstream ss(line);
        while (ss >> token) {
            tokens.push_back(token);
        }

        if (tokens.size() >= 5) {
            try {
                std::string typeCode = tokens[0];
                int accNum = std::stoi(tokens[1]);
                std::string pin = tokens.back();
                double balance = std::stod(tokens[tokens.size() - 2]);

                std::string name = "";
                for (size_t i = 2; i <= tokens.size() - 3; ++i) {
                    if (i > 2) name += " ";
                    name += tokens[i];
                }

                if (typeCode == "S" || typeCode == "s") {
                    accounts.push_back(new SavingsAccount(accNum, name, balance, pin));
                } else if (typeCode == "C" || typeCode == "c") {
                    accounts.push_back(new CurrentAccount(accNum, name, balance, pin));
                }
            } catch (const std::exception& e) {
                std::cerr << "Warning: Skipping malformed account entry line: \"" << line << "\" (" << e.what() << ")\n";
            }
        }
    }

    return accounts;
}

void FileManager::saveTransaction(const Transaction& transaction, const std::string& filename) {
    std::ofstream outFile(filename, std::ios::app);
    if (!outFile) {
        std::cerr << "Error: Could not open transactions file for writing: " << filename << "\n";
        return;
    }
    outFile << transaction.toFileFormat() << "\n";
}

std::vector<Transaction> FileManager::loadTransactions(const std::string& filename) {
    std::vector<Transaction> transactions;
    std::ifstream inFile(filename);
    if (!inFile) {
        return transactions;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;
        Transaction t = Transaction::fromFileLine(line);
        if (t.getAccountNumber() != 0) {
            transactions.push_back(t);
        }
    }

    return transactions;
}
