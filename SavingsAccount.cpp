#include "SavingsAccount.h"
#include <iostream>
#include <iomanip>

SavingsAccount::SavingsAccount(int accNum, const std::string& name, double bal, const std::string& p)
    : Account(accNum, name, bal, p, MINIMUM_BALANCE) {}

bool SavingsAccount::withdraw(double amount) {
    if (amount <= 0) {
        return false;
    }
    if (balance - amount >= MINIMUM_BALANCE) {
        balance -= amount;
        return true;
    }
    return false;
}

std::string SavingsAccount::getAccountType() const {
    return "Savings";
}
