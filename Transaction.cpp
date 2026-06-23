#include "Transaction.h"
#include <iostream>
#include <iomanip>
#include <sstream>

Transaction::Transaction(int accNum, const std::string& type, double amt, const std::string& dt)
    : accountNumber(accNum), transactionType(type), amount(amt), dateTime(dt) {}

int Transaction::getAccountNumber() const {
    return accountNumber;
}

std::string Transaction::getTransactionType() const {
    return transactionType;
}

double Transaction::getAmount() const {
    return amount;
}

std::string Transaction::getDateTime() const {
    return dateTime;
}

void Transaction::display() const {
    std::cout << "[" << dateTime << "] "
              << std::left << std::setw(10) << transactionType << ": "
              << "$" << std::fixed << std::setprecision(2) << amount << "\n";
}

std::string Transaction::toFileFormat() const {
    std::stringstream ss;
    ss << accountNumber << " " << transactionType << " " 
       << std::fixed << std::setprecision(2) << amount << " " << dateTime;
    return ss.str();
}

Transaction Transaction::fromFileLine(const std::string& line) {
    std::stringstream ss(line);
    int accNum = 0;
    std::string type;
    double amt = 0.0;
    std::string dt;
    
    if (ss >> accNum >> type >> amt >> dt) {
        return Transaction(accNum, type, amt, dt);
    }
    return Transaction(0, "", 0.0, "");
}
