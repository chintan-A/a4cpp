#include <iostream>
#include <string>
using namespace std;

class BankAccount {
protected:
    int accountNumber;
    string accountHolderName;
    double balance;

public:
    BankAccount(int accNo, string name, double bal = 0.0)
        : accountNumber(accNo), accountHolderName(name), balance(bal) {}

    int getAccountNumber() const { return accountNumber; }
    string getAccountHolderName() const { return accountHolderName; }
    double getBalance() const { return balance; }

    virtual void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposited: " << amount << "\n";
        } else {
            cout << "Invalid deposit amount!\n";
        }
    }

    virtual void withdraw(double amount) {
        if (amount > 0 && balance >= amount) {
            balance -= amount;
            cout << "Withdrawn: " << amount << "\n";
        } else {
            cout << "Insufficient balance!\n";
        }
    }

    virtual void displayAccountInfo() const {
        cout << "\nAccount Number: " << accountNumber
             << "\nHolder Name: " << accountHolderName
             << "\nBalance: " << balance << "\n";
    }

    virtual ~BankAccount() {}
};

class SavingsAccount : public BankAccount {
    double interestRate;

public:
    SavingsAccount(int accNo, string name, double bal, double rate)
        : BankAccount(accNo, name, bal), interestRate(rate) {}

    double calculateInterest() const {
        return balance * interestRate / 100;
    }

    void displayAccountInfo() const override {
        BankAccount::displayAccountInfo();
        cout << "Account Type: Savings\nInterest Rate: " << interestRate << "%\n";
        cout << "Interest (on current balance): " << calculateInterest() << "\n";
    }
};

class CheckingAccount : public BankAccount {
    double overdraftLimit;

public:
    CheckingAccount(int accNo, string name, double bal, double limit)
        : BankAccount(accNo, name, bal), overdraftLimit(limit) {}

    void withdraw(double amount) override {
        if (amount > 0 && balance + overdraftLimit >= amount) {
            balance -= amount;
            cout << "Withdrawn: " << amount << "\n";
        } else {
            cout << "Withdrawal exceeds overdraft limit!\n";
        }
    }

    void displayAccountInfo() const override {
        BankAccount::displayAccountInfo();
        cout << "Account Type: Checking\nOverdraft Limit: " << overdraftLimit << "\n";
    }
};

class FixedDepositAccount : public BankAccount {
    int term;
    double interestRate;

public:
    FixedDepositAccount(int accNo, string name, double bal, int t, double rate)
        : BankAccount(accNo, name, bal), term(t), interestRate(rate) {}

    double calculateInterest() const {
        return balance * interestRate * term / (12 * 100);
    }

    void displayAccountInfo() const override {
        BankAccount::displayAccountInfo();
        cout << "Account Type: Fixed Deposit\nTerm: " << term << " months\n";
        cout << "Maturity Interest: " << calculateInterest() << "\n";
    }
};

int main() {
    const int MAX_ACCOUNTS = 100;
    BankAccount* accounts[MAX_ACCOUNTS];
    int accountCount = 0;
    int choice;

    do {
        cout << "\n====== Banking System Menu ======\n";
        cout << "1. Create Savings Account\n";
        cout << "2. Create Checking Account\n";
        cout << "3. Create Fixed Deposit Account\n";
        cout << "4. Deposit\n";
        cout << "5. Withdraw\n";
        cout << "6. Display Account Info\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            int accNo; string name; double bal, rate;
            cout << "Enter Account No, Name, Balance, Interest Rate: ";
            cin >> accNo >> name >> bal >> rate;
            accounts[accountCount++] = new SavingsAccount(accNo, name, bal, rate);
        }
        else if (choice == 2) {
            int accNo; string name; double bal, limit;
            cout << "Enter Account No, Name, Balance, Overdraft Limit: ";
            cin >> accNo >> name >> bal >> limit;
            accounts[accountCount++] = new CheckingAccount(accNo, name, bal, limit);
        }
        else if (choice == 3) {
            int accNo, term; string name; double bal, rate;
            cout << "Enter Account No, Name, Balance, Term (months), Interest Rate: ";
            cin >> accNo >> name >> bal >> term >> rate;
            accounts[accountCount++] = new FixedDepositAccount(accNo, name, bal, term, rate);
        }
        else if (choice == 4) {
            int accNo; double amt;
            cout << "Enter Account No and Deposit Amount: ";
            cin >> accNo >> amt;
            for (int i = 0; i < accountCount; i++) {
                if (accounts[i]->getAccountNumber() == accNo) {
                    accounts[i]->deposit(amt);
                }
            }
        }
        else if (choice == 5) {
            int accNo; double amt;
            cout << "Enter Account No and Withdraw Amount: ";
            cin >> accNo >> amt;
            for (int i = 0; i < accountCount; i++) {
                if (accounts[i]->getAccountNumber() == accNo) {
                    accounts[i]->withdraw(amt);
                }
            }
        }
        else if (choice == 6) {
            int accNo;
            cout << "Enter Account No: ";
            cin >> accNo;
            for (int i = 0; i < accountCount; i++) {
                if (accounts[i]->getAccountNumber() == accNo) {
                    accounts[i]->displayAccountInfo();
                }
            }
        }

    } while (choice != 7);

    for (int i = 0; i < accountCount; i++) {
        delete accounts[i];
    }

    cout << "Exiting Banking System...\n";
    return 0;
}
