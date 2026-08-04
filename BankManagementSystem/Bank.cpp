#include "Bank.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <ctime>
#include <iomanip>
#include <algorithm>

Bank::Bank() {
    loadAccounts();
}

Bank::~Bank() {
    saveAccounts();
}

std::string Bank::generateAccountNumber() const {
    // Simple sequential-like generator based on current size + timestamp
    static int counter = 1000;
    return "ACC" + std::to_string(++counter) + std::to_string(time(nullptr) % 10000);
}

Account* Bank::findAccount(const std::string& accNo) {
    for (auto& acc : accounts) {
        if (acc->getAccountNumber() == accNo)
            return acc.get();
    }
    return nullptr;
}

const Account* Bank::findAccount(const std::string& accNo) const {
    for (const auto& acc : accounts) {
        if (acc->getAccountNumber() == accNo)
            return acc.get();
    }
    return nullptr;
}

void Bank::createAccount() {
    std::string name, pin, type;
    double initialDeposit = 0.0;

    std::cout << "\n===== Create New Account =====\n";
    std::cout << "Enter Holder Name: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, name);

    std::cout << "Enter 4-digit PIN: ";
    std::cin >> pin;

    std::cout << "Account Type (1 = Savings, 2 = Current): ";
    int choice;
    std::cin >> choice;

    std::cout << "Initial Deposit: ";
    std::cin >> initialDeposit;

    std::string accNo = generateAccountNumber();

    if (choice == 1) {
        if (initialDeposit < 500) {
            std::cout << "Minimum initial deposit for Savings is 500.\n";
            return;
        }
        accounts.push_back(std::make_unique<SavingsAccount>(accNo, name, pin, initialDeposit));
        std::cout << "Savings Account created successfully!\n";
    } else if (choice == 2) {
        accounts.push_back(std::make_unique<CurrentAccount>(accNo, name, pin, initialDeposit));
        std::cout << "Current Account created successfully!\n";
    } else {
        std::cout << "Invalid account type.\n";
        return;
    }

    std::cout << "Your Account Number is: " << accNo << "\n";
    saveAccounts();
}

void Bank::closeAccount() {
    std::string accNo, pin;
    std::cout << "\n===== Close Account =====\n";
    std::cout << "Enter Account Number: ";
    std::cin >> accNo;
    std::cout << "Enter PIN: ";
    std::cin >> pin;

    auto it = std::find_if(accounts.begin(), accounts.end(),
        [&](const std::unique_ptr<Account>& a) {
            return a->getAccountNumber() == accNo && a->authenticate(pin);
        });

    if (it != accounts.end()) {
        std::cout << "Account closed. Final balance returned: "
                  << (*it)->getBalance() << "\n";
        accounts.erase(it);
        saveAccounts();
    } else {
        std::cout << "Account not found or incorrect PIN.\n";
    }
}

void Bank::displayAllAccounts() const {
    if (accounts.empty()) {
        std::cout << "No accounts found.\n";
        return;
    }
    std::cout << "\n===== All Accounts =====\n";
    for (const auto& acc : accounts) {
        acc->displayInfo();
    }
}

void Bank::deposit() {
    std::string accNo, pin;
    double amount;

    std::cout << "\n===== Deposit =====\n";
    std::cout << "Account Number: ";
    std::cin >> accNo;
    std::cout << "PIN: ";
    std::cin >> pin;
    std::cout << "Amount: ";
    std::cin >> amount;

    Account* acc = findAccount(accNo);
    if (acc && acc->authenticate(pin)) {
        if (acc->deposit(amount)) {
            saveAccounts();
        }
    } else {
        std::cout << "Invalid account or PIN.\n";
    }
}

void Bank::withdraw() {
    std::string accNo, pin;
    double amount;

    std::cout << "\n===== Withdraw =====\n";
    std::cout << "Account Number: ";
    std::cin >> accNo;
    std::cout << "PIN: ";
    std::cin >> pin;
    std::cout << "Amount: ";
    std::cin >> amount;

    Account* acc = findAccount(accNo);
    if (acc && acc->authenticate(pin)) {
        if (acc->withdraw(amount)) {
            saveAccounts();
        }
    } else {
        std::cout << "Invalid account or PIN.\n";
    }
}

void Bank::transfer() {
    std::string fromAcc, toAcc, pin;
    double amount;

    std::cout << "\n===== Transfer =====\n";
    std::cout << "From Account: ";
    std::cin >> fromAcc;
    std::cout << "To Account: ";
    std::cin >> toAcc;
    std::cout << "PIN of From Account: ";
    std::cin >> pin;
    std::cout << "Amount: ";
    std::cin >> amount;

    Account* source = findAccount(fromAcc);
    Account* dest   = findAccount(toAcc);

    if (!source || !dest) {
        std::cout << "One or both accounts not found.\n";
        return;
    }
    if (!source->authenticate(pin)) {
        std::cout << "Incorrect PIN.\n";
        return;
    }
    if (source->withdraw(amount)) {
        dest->deposit(amount);
        saveAccounts();
        std::cout << "Transfer successful.\n";
    }
}

void Bank::checkBalance() {
    std::string accNo, pin;
    std::cout << "\n===== Check Balance =====\n";
    std::cout << "Account Number: ";
    std::cin >> accNo;
    std::cout << "PIN: ";
    std::cin >> pin;

    Account* acc = findAccount(accNo);
    if (acc && acc->authenticate(pin)) {
        acc->displayInfo();
    } else {
        std::cout << "Invalid account or PIN.\n";
    }
}

void Bank::applyMonthlyInterest() {
    std::cout << "\n===== Applying Monthly Interest =====\n";
    for (auto& acc : accounts) {
        acc->applyInterest();
    }
    saveAccounts();
    std::cout << "Interest applied to all eligible accounts.\n";
}

void Bank::saveAccounts() const {
    std::ofstream out(dataFile, std::ios::binary);
    if (!out) {
        std::cerr << "Error opening file for writing.\n";
        return;
    }

    size_t count = accounts.size();
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (const auto& acc : accounts) {
        // Write type first
        std::string type = acc->getAccountType();
        size_t len = type.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(type.c_str(), len);

        // Then the rest via polymorphic save
        // We use a text approach mixed for simplicity & readability
        // (For stronger security one would encrypt the whole file)
        acc->saveToFile(out);
    }
    out.close();
}

void Bank::loadAccounts() {
    std::ifstream in(dataFile, std::ios::binary);
    if (!in) {
        // First run – no file yet
        return;
    }

    size_t count = 0;
    in.read(reinterpret_cast<char*>(&count), sizeof(count));

    for (size_t i = 0; i < count; ++i) {
        size_t len = 0;
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string type(len, '\0');
        in.read(&type[0], len);

        std::unique_ptr<Account> acc;
        if (type == "Savings") {
            acc = std::make_unique<SavingsAccount>();
        } else if (type == "Current") {
            acc = std::make_unique<CurrentAccount>();
        } else {
            continue;
        }

        acc->loadFromFile(in);
        accounts.push_back(std::move(acc));
    }
    in.close();
}

void Bank::run() {
    int choice;
    do {
        std::cout << "\n========================================\n"
                  << "       BANK MANAGEMENT SYSTEM\n"
                  << "========================================\n"
                  << "1. Create Account\n"
                  << "2. Deposit\n"
                  << "3. Withdraw\n"
                  << "4. Transfer\n"
                  << "5. Check Balance\n"
                  << "6. Close Account\n"
                  << "7. Display All Accounts (Admin)\n"
                  << "8. Apply Monthly Interest\n"
                  << "9. Exit\n"
                  << "========================================\n"
                  << "Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: transfer(); break;
            case 5: checkBalance(); break;
            case 6: closeAccount(); break;
            case 7: displayAllAccounts(); break;
            case 8: applyMonthlyInterest(); break;
            case 9: std::cout << "Thank you for using the system!\n"; break;
            default: std::cout << "Invalid choice.\n";
        }
    } while (choice != 9);
}