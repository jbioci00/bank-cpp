#include "Account.h"
#include <stdexcept>
#include <iostream>

Account::Account(int id, std::string owner, double balance)
    : id(id), owner(owner), balance(balance) {}

int Account::getId() const {
    return id;
}

std::string Account::getOwner() const {
    return owner;
}

double Account::getBalance() const {
    return balance;
}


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

