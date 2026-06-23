#ifndef CURRENTACCOUNT_H
#define CURRENTACCOUNT_H

#include "Account.h"

class CurrentAccount : public Account {
public:
    static constexpr double MINIMUM_BALANCE = 500.0;

    CurrentAccount(int accNum, const std::string& name, double bal, const std::string& p);

    bool withdraw(double amount) override;
    std::string getAccountType() const override;
};

#endif // CURRENTACCOUNT_H
