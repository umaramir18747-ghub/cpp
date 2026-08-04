#ifndef SAVINGSACCOUNT_H
#define SAVINGSACCOUNT_H

#include "Account.h"

class SavingsAccount : public Account {
private:
    double interestRate;          // annual interest rate (e.g. 0.04 = 4%)
    static constexpr double MIN_BALANCE = 500.0;

public:
    SavingsAccount();
    SavingsAccount(const std::string& accNo, const std::string& name,
                   const std::string& pin, double bal, double rate = 0.04);

    bool withdraw(double amount) override;
    void applyInterest() override;
    void displayInfo() const override;

    void saveToFile(std::ofstream& out) const override;
    void loadFromFile(std::ifstream& in) override;
};

#endif