#ifndef SAVINGSACCOUNT_H
#define SAVINGSACCOUNT_H

#include "Account.h"

class SavingsAccount : public Account {
public:
    static constexpr double MINIMUM_BALANCE = 1000.0;

    SavingsAccount(int accNum, const std::string& name, double bal, const std::string& p);

    bool withdraw(double amount) override;
    std::string getAccountType() const override;
};

#endif // SAVINGSACCOUNT_H
