#pragma once
#include <string>
#include <iostream>

class Account {
private:
    int id;
    std::string owner;
    double balance;
public:
    Account(int id, std::string owner, double balance = 0.0);

    int getId() const;
    std::string getOwner() const;
    double getBalance() const;
    void deposit(double amount);
    void withdraw(double amount);
};
