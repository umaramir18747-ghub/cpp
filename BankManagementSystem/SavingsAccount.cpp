#include "SavingsAccount.h"
#include <iomanip>

SavingsAccount::SavingsAccount()
    : Account(), interestRate(0.04) {
    accountType = "Savings";
}

SavingsAccount::SavingsAccount(const std::string& accNo, const std::string& name,
                               const std::string& pin, double bal, double rate)
    : Account(accNo, name, pin, bal, "Savings"), interestRate(rate) {}

bool SavingsAccount::withdraw(double amount) {
    if (amount <= 0) {
        std::cout << "Invalid withdrawal amount.\n";
        return false;
    }
    if (balance - amount < MIN_BALANCE) {
        std::cout << "Cannot withdraw. Minimum balance of "
                  << MIN_BALANCE << " must be maintained.\n";
        return false;
    }
    return Account::withdraw(amount);
}

void SavingsAccount::applyInterest() {
    double interest = balance * (interestRate / 12.0); // monthly interest
    balance += interest;
    std::cout << "Interest applied: " << std::fixed << std::setprecision(2)
              << interest << "\n";
}

void SavingsAccount::displayInfo() const {
    Account::displayInfo();
    std::cout << "Interest Rate  : " << std::fixed << std::setprecision(2)
              << (interestRate * 100) << "%\n"
              << "Min Balance    : " << MIN_BALANCE << "\n";
}

void SavingsAccount::saveToFile(std::ofstream& out) const {
    Account::saveToFile(out);
    out << interestRate << "\n";
}

void SavingsAccount::loadFromFile(std::ifstream& in) {
    Account::loadFromFile(in);
    in >> interestRate;
    in.ignore();
}