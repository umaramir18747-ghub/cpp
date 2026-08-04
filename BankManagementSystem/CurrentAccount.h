#ifndef CURRENTACCOUNT_H
#define CURRENTACCOUNT_H

#include "Account.h"

class CurrentAccount : public Account {
private:
    double overdraftLimit;

public:
    CurrentAccount();
    CurrentAccount(const std::string& accNo, const std::string& name,
                   const std::string& pin, double bal, double overdraft = 10000.0);

    bool withdraw(double amount) override;
    void applyInterest() override; // no interest for current accounts
    void displayInfo() const override;

    void saveToFile(std::ofstream& out) const override;
    void loadFromFile(std::ifstream& in) override;
};

#endif