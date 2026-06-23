#include "Account.h"
#include <iostream>
#include <iomanip>

Account::Account(int accNum, const std::string& name, double bal, const std::string& p, double minBal)
    : accountNumber(accNum), holderName(name), balance(bal), pin(p), minimumBalance(minBal) {}

Account::~Account() {}

int Account::getAccountNumber() const {
    return accountNumber;
}

std::string Account::getHolderName() const {
    return holderName;
}

double Account::getBalance() const {
    return balance;
}

std::string Account::getPin() const {
    return pin;
}

double Account::getMinimumBalance() const {
    return minimumBalance;
}

void Account::setHolderName(const std::string& name) {
    holderName = name;
}

void Account::setPin(const std::string& p) {
    pin = p;
}

void Account::deposit(double amount) {
    if (amount > 0) {
        balance += amount;
    }
}

void Account::display() const {
    std::cout << "Account Number : " << accountNumber << "\n";
    std::cout << "Holder Name    : " << holderName << "\n";
    std::cout << "Account Type   : " << getAccountType() << "\n";
    std::cout << "Balance        : $" << std::fixed << std::setprecision(2) << balance << "\n";
    std::cout << "Min Balance Req: $" << std::fixed << std::setprecision(2) << minimumBalance << "\n";
}
