#ifndef BANK_H
#define BANK_H

#include "Account.h"
#include "SavingsAccount.h"
#include "CurrentAccount.h"
#include <vector>
#include <memory>
#include <string>

class Bank {
private:
    std::vector<std::unique_ptr<Account>> accounts;
    const std::string dataFile = "accounts.dat";

    std::string generateAccountNumber() const;
    Account* findAccount(const std::string& accNo);
    const Account* findAccount(const std::string& accNo) const;

public:
    Bank();
    ~Bank();

    // Account management
    void createAccount();
    void closeAccount();
    void displayAllAccounts() const;

    // Transactions
    void deposit();
    void withdraw();
    void transfer();
    void checkBalance();
    void applyMonthlyInterest();

    // Secure file persistence
    void saveAccounts() const;
    void loadAccounts();

    // Menu
    void run();
};

#endif