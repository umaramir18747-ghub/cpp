#include "Account.h"
#include <sstream>
#include <iomanip>

Account::Account()
    : accountNumber(""), holderName(""), pin(""), balance(0.0), accountType("Base") {}

Account::Account(const std::string& accNo, const std::string& name,
                 const std::string& pin, double bal, const std::string& type)
    : accountNumber(accNo), holderName(name), pin(hashPin(pin)),
      balance(bal), accountType(type) {}

std::string Account::hashPin(const std::string& pin) {
    // Simple deterministic hash (for educational purposes only)
    unsigned long hash = 5381;
    for (char c : pin) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    std::ostringstream oss;
    oss << std::hex << hash;
    return oss.str();
}

std::string Account::getAccountNumber() const { return accountNumber; }
std::string Account::getHolderName() const { return holderName; }
double Account::getBalance() const { return balance; }
std::string Account::getAccountType() const { return accountType; }

bool Account::authenticate(const std::string& inputPin) const {
    return pin == hashPin(inputPin);
}

bool Account::deposit(double amount) {
    if (amount <= 0) {
        std::cout << "Invalid deposit amount.\n";
        return false;
    }
    balance += amount;
    std::cout << "Deposited: " << std::fixed << std::setprecision(2) << amount << "\n";
    return true;
}

bool Account::withdraw(double amount) {
    if (amount <= 0) {
        std::cout << "Invalid withdrawal amount.\n";
        return false;
    }
    if (amount > balance) {
        std::cout << "Insufficient balance.\n";
        return false;
    }
    balance -= amount;
    std::cout << "Withdrawn: " << std::fixed << std::setprecision(2) << amount << "\n";
    return true;
}

void Account::displayInfo() const {
    std::cout << "----------------------------------------\n"
              << "Account Number : " << accountNumber << "\n"
              << "Holder Name    : " << holderName << "\n"
              << "Account Type   : " << accountType << "\n"
              << "Balance        : " << std::fixed << std::setprecision(2) << balance << "\n"
              << "----------------------------------------\n";
}

void Account::saveToFile(std::ofstream& out) const {
    out << accountType << "\n"
        << accountNumber << "\n"
        << holderName << "\n"
        << pin << "\n"
        << balance << "\n";
}

void Account::loadFromFile(std::ifstream& in) {
    std::getline(in, accountNumber);
    std::getline(in, holderName);
    std::getline(in, pin);
    in >> balance;
    in.ignore(); // consume newline
}