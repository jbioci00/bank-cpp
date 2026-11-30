#pragma once
#include <string>
#include <vector>
#include "Account.h"

class Bank {
private:
    std::vector<Account> accounts;
    int nextId = 1;
public:
    int createAccount(const std::string& owner, double initial = 0.0);
    Account& findAccount(int id);
    void transfer(int fromId, int toId, double amount);
    void printAll() const;
};