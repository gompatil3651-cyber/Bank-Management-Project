#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>

class Account {
protected:
    int accountNumber;
    std::string holderName;
    double balance;
    std::string pin;
    double minimumBalance;

public:
    Account(int accNum, const std::string& name, double bal, const std::string& p, double minBal);
    virtual ~Account();

    int getAccountNumber() const;
    std::string getHolderName() const;
    double getBalance() const;
    std::string getPin() const;
    double getMinimumBalance() const;

    void setHolderName(const std::string& name);
    void setPin(const std::string& p);

    virtual void deposit(double amount);
    virtual bool withdraw(double amount) = 0;
    virtual void display() const;
    virtual std::string getAccountType() const = 0;
};

#endif // ACCOUNT_H
