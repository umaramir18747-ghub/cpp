#include "CurrentAccount.h"
#include <iomanip>

CurrentAccount::CurrentAccount()
    : Account(), overdraftLimit(10000.0) {
    accountType = "Current";
}

CurrentAccount::CurrentAccount(const std::string& accNo, const std::string& name,
                               const std::string& pin, double bal, double overdraft)
    : Account(accNo, name, pin, bal, "Current"), overdraftLimit(overdraft) {}

bool CurrentAccount::withdraw(double amount) {
    if (amount <= 0) {
        std::cout << "Invalid withdrawal amount.\n";
        return false;
    }
    if (balance - amount < -overdraftLimit) {
        std::cout << "Exceeds overdraft limit of " << overdraftLimit << "\n";
        return false;
    }
    balance -= amount;
    std::cout << "Withdrawn: " << std::fixed << std::setprecision(2) << amount << "\n";
    return true;
}

void CurrentAccount::applyInterest() {
    // Current accounts typically do not earn interest
    std::cout << "No interest applied on Current accounts.\n";
}

void CurrentAccount::displayInfo() const {
    Account::displayInfo();
    std::cout << "Overdraft Limit: " << std::fixed << std::setprecision(2)
              << overdraftLimit << "\n";
}

void CurrentAccount::saveToFile(std::ofstream& out) const {
    Account::saveToFile(out);
    out << overdraftLimit << "\n";
}

void CurrentAccount::loadFromFile(std::ifstream& in) {
    Account::loadFromFile(in);
    in >> overdraftLimit;
    in.ignore();
}