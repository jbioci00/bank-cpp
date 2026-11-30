#include "Account.h"
#include <stdexcept>
#include <iostream>

void Account::deposit(double amount) {
    if (amount <= 0)
        throw std::invalid_argument("Iznos mora biti pozitivan");
    balance += amount;
}

void Account::withdraw(double amount) {
    if (amount <= 0)
        throw std::invalid_argument("Iznos mora biti pozitivan");
    if (amount > balance)
        throw std::runtime_error("Nedovoljno sredstava");
    balance -= amount;
}

int Account::getId() const {
    return id;
}

std::string Account::getOwner() const {
    return owner;
}

double Account::getBalance() const {
    return balance;
}



