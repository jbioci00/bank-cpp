#include <iostream>
#include <string>
#include <stdexcept>
#include "Bank.h"
using namespace std;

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