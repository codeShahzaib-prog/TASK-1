#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

class Transaction {
public:
    string type;
    double amount;
    string details;

    Transaction(string t, double a, string d) {
        type = t;
        amount = a;
        details = d;
    }
};

class Account {
private:
    int accountNumber;
    double balance;
    vector<Transaction> transactions;

public:
    Account(int accNo) {
        accountNumber = accNo;
        balance = 0;
    }

    int getAccountNumber() {
        return accountNumber;
    }

    double getBalance() {
        return balance;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            transactions.push_back(Transaction("Deposit", amount, "Cash Deposit"));
        }
    }

    bool withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            transactions.push_back(Transaction("Withdraw", amount, "Cash Withdraw"));
            return true;
        }
        return false;
    }

    bool transfer(Account &to, double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            to.balance += amount;

            transactions.push_back(Transaction("Transfer Out", amount, "Transfer to Account"));
            to.transactions.push_back(Transaction("Transfer In", amount, "Transfer from Account"));
            return true;
        }
        return false;
    }

    void showTransactions() {
        for (auto &t : transactions) {
            cout << t.type << " | " << t.amount << " | " << t.details << endl;
        }
    }

    void showInfo() {
        cout << "Account No: " << accountNumber << endl;
        cout << "Balance: " << fixed << setprecision(2) << balance << endl;
    }
};

class Customer {
private:
    string name;
    int customerId;
    vector<Account> accounts;

public:
    Customer(string n, int id) {
        name = n;
        customerId = id;
    }

    void addAccount(int accNo) {
        accounts.push_back(Account(accNo));
    }

    Account* getAccount(int accNo) {
        for (auto &acc : accounts) {
            if (acc.getAccountNumber() == accNo) {
                return &acc;
            }
        }
        return nullptr;
    }

    void showCustomerInfo() {
        cout << "Customer Name: " << name << endl;
        cout << "Customer ID: " << customerId << endl;
        cout << "Accounts: " << accounts.size() << endl;
    }
};

int main() {
    Customer c1("Ali", 101);

    c1.addAccount(1001);
    c1.addAccount(1002);

    Account* a1 = c1.getAccount(1001);
    Account* a2 = c1.getAccount(1002);

    if (a1 && a2) {
        a1->deposit(5000);
        a1->withdraw(1000);
        a1->transfer(*a2, 1500);
    }

    c1.showCustomerInfo();

    if (a1) {
        a1->showInfo();
        a1->showTransactions();
    }

    if (a2) {
        a2->showInfo();
        a2->showTransactions();
    }

    return 0;
}