#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <fstream>
#include <iostream>

class Account {
protected:
    std::string accountNumber;
    std::string holderName;
    std::string pin;          // stored hashed (simple hash for demo)
    double balance;
    std::string accountType;

    // Simple hash for PIN (demo purposes – replace with proper crypto in production)
    static std::string hashPin(const std::string& pin);

public:
    Account();
    Account(const std::string& accNo, const std::string& name,
            const std::string& pin, double bal, const std::string& type);

    virtual ~Account() = default;

    // Getters (encapsulation)
    std::string getAccountNumber() const;
    std::string getHolderName() const;
    double getBalance() const;
    std::string getAccountType() const;

    // Authentication
    bool authenticate(const std::string& inputPin) const;

    // Core operations
    virtual bool deposit(double amount);
    virtual bool withdraw(double amount);
    virtual void displayInfo() const;

    // File operations
    virtual void saveToFile(std::ofstream& out) const;
    virtual void loadFromFile(std::ifstream& in);

    // Pure virtual for interest calculation (polymorphism)
    virtual void applyInterest() = 0;
};

#endif