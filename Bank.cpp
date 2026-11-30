#include "Bank.h" 
#include <stdexcept>
#include <iostream>

int Bank::createAccount(const std::string& owner, double initial) {
    if (initial < 0)
        throw std::invalid_argument("Pocetno stanje ne smije biti negativno");
    accounts.push_back(Account(nextId, owner, initial));
    return nextId++;
}

Account& Bank::findAccount(int id) {
    for (Account& acc : accounts)
        if (acc.getId() == id)
            return acc;
    throw std::runtime_error("Racun ne postoji");
}

void Bank::transfer(int fromId, int toId, double amount) {
    Account& from = findAccount(fromId);
    Account& to = findAccount(toId);

    from.withdraw(amount);
    to.deposit(amount);
}

void Bank::printAll() const {
    if (accounts.empty()) {
        std::cout << "Nema racuna." << std::endl;
        return;
    }
    for (const Account& acc : accounts)
        std::cout << acc.getId() << " | " << acc.getOwner()
                  << " | " << acc.getBalance() << std::endl;
}