#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

//klasa koja predstavlja bankovni racun
class Account {
private:
    int id;
    string owner;
    double balance;

public:
    Account(int id, string owner, double balance = 0.0) //konstruktor koji prima id, ime vlasnika i pocetno stanje
        : id(id), owner(owner), balance(balance) {}

    int getId() const { return id; } //getter jer je metoda koja vraca vrijednost privatnog atributa id
    string getOwner() const { return owner; } //getter jer je metoda koja vraca vrijednost privatnog atributa owner
    double getBalance() const { return balance; } //getter jer je metoda koja vraca vrijednost privatnog atributa balance

    void deposit(double amount) {
        if (amount <= 0)
            throw invalid_argument("Iznos mora biti pozitivan");
        balance += amount;
    }

    void withdraw(double amount) {
        if (amount <= 0)
            throw invalid_argument("Iznos mora biti pozitivan");
        if (amount > balance)
            throw runtime_error("Nedovoljno sredstava");
        balance -= amount;
    }
};

// ---------- Banka ----------
class Bank {
private:
    vector<Account> accounts;
    int nextId = 1;

public:
    int createAccount(const string& owner, double initial = 0.0) {
        if (initial < 0)
            throw invalid_argument("Pocetno stanje ne smije biti negativno");
        accounts.push_back(Account(nextId, owner, initial));
        return nextId++;
    }

    Account& findAccount(int id) {
        for (Account& acc : accounts)
            if (acc.getId() == id)
                return acc;
        throw runtime_error("Racun ne postoji");
    }

    void transfer(int fromId, int toId, double amount) {
        Account& from = findAccount(fromId);
        Account& to = findAccount(toId);
        from.withdraw(amount);
        to.deposit(amount);
    }

    void printAll() const {
        if (accounts.empty()) {
            cout << "Nema racuna." << endl;
            return;
        }
        for (const Account& acc : accounts)
            cout << acc.getId() << " | " << acc.getOwner()
                 << " | " << acc.getBalance() << endl;
    }
};

//unos broja s provjerom ispravnosti
double readNumber(const string& prompt) {
    double x;
    cout << prompt;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Neispravan unos, pokusaj ponovno: ";
    }
    return x;
}

int main() {
    Bank bank;
    int choice = -1;

    while (choice != 0) {
        cout << "\n1 - Novi racun\n"
             << "2 - Uplata\n"
             << "3 - Isplata\n"
             << "4 - Prijenos\n"
             << "5 - Ispis racuna\n"
             << "0 - Izlaz\n";
        choice = (int)readNumber("Odaberi: ");

        try {
            switch (choice) {
            case 1: {
                string owner;
                cout << "Ime vlasnika: ";
                cin >> owner;
                double initial = readNumber("Pocetno stanje: ");
                int id = bank.createAccount(owner, initial);
                cout << "Racun kreiran, id: " << id << endl;
                break;
            }
            case 2: {
                int id = (int)readNumber("Id racuna: ");
                double amount = readNumber("Iznos: ");
                bank.findAccount(id).deposit(amount);
                cout << "Uplaceno." << endl;
                break;
            }
            case 3: {
                int id = (int)readNumber("Id racuna: ");
                double amount = readNumber("Iznos: ");
                bank.findAccount(id).withdraw(amount);
                cout << "Isplaceno." << endl;
                break;
            }
            case 4: {
                int from = (int)readNumber("Id racuna s kojeg saljes: ");
                int to = (int)readNumber("Id racuna na koji saljes: ");
                double amount = readNumber("Iznos: ");
                bank.transfer(from, to, amount);
                cout << "Preneseno." << endl;
                break;
            }
            case 5:
                bank.printAll();
                break;
            case 0:
                cout << "Dovidenja." << endl;
                break;
            default:
                cout << "Nepoznata opcija." << endl;
            }
        } catch (const exception& e) {
            cout << "Greska: " << e.what() << endl;
        }
    }
    return 0;
}