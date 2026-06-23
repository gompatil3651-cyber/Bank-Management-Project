#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <vector>
#include <string>
#include "Account.h"
#include "Transaction.h"

class FileManager {
public:
    static void saveAccounts(const std::vector<Account*>& accounts, const std::string& filename);
    static std::vector<Account*> loadAccounts(const std::string& filename);
    static void saveTransaction(const Transaction& transaction, const std::string& filename);
    static std::vector<Transaction> loadTransactions(const std::string& filename);
};

#endif // FILEMANAGER_H
