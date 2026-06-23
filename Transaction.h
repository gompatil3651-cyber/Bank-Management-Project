#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

class Transaction {
private:
    int accountNumber;
    std::string transactionType; // "Deposit" or "Withdraw"
    double amount;
    std::string dateTime;       // Format: YYYY-MM-DD_HH:MM

public:
    Transaction(int accNum, const std::string& type, double amt, const std::string& dt);

    int getAccountNumber() const;
    std::string getTransactionType() const;
    double getAmount() const;
    std::string getDateTime() const;

    void display() const;
    std::string toFileFormat() const;
    static Transaction fromFileLine(const std::string& line);
};

#endif // TRANSACTION_H
