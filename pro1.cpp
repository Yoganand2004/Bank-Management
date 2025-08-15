#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <algorithm>

// Base Account class
class Account {
protected:
    std::string accountHolderName;
    std::string accountNumber;
    double balance;
    static int totalAccounts;

public:
    // Constructor
    Account(const std::string& name, const std::string& accNum, double initialBalance) 
        : accountHolderName(name), accountNumber(accNum), balance(initialBalance) {
        if (initialBalance < 0) {
            throw std::invalid_argument("Initial balance cannot be negative");
        }
        totalAccounts++;
        std::cout << "Account created successfully for " << name << std::endl;
    }

    // Virtual destructor for proper cleanup in derived classes
    virtual ~Account() {
        totalAccounts--;
    }

    // Virtual functions for polymorphism
    virtual void deposit(double amount) {
        if (amount <= 0) {
            throw std::invalid_argument("Deposit amount must be positive");
        }
        balance += amount;
        std::cout << "Deposited $" << std::fixed << std::setprecision(2) << amount 
                  << " to account " << accountNumber << std::endl;
    }

    virtual bool withdraw(double amount) {
        if (amount <= 0) {
            throw std::invalid_argument("Withdrawal amount must be positive");
        }
        if (amount > balance) {
            std::cout << "Insufficient funds! Current balance: $" 
                      << std::fixed << std::setprecision(2) << balance << std::endl;
            return false;
        }
        balance -= amount;
        std::cout << "Withdrawn $" << std::fixed << std::setprecision(2) << amount 
                  << " from account " << accountNumber << std::endl;
        return true;
    }

    // Getters
    std::string getName() const { return accountHolderName; }
    std::string getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }
    static int getTotalAccounts() { return totalAccounts; }

    // Display account information
    virtual void displayAccountInfo() const {
        std::cout << "\n=== Account Information ===" << std::endl;
        std::cout << "Account Holder: " << accountHolderName << std::endl;
        std::cout << "Account Number: " << accountNumber << std::endl;
        std::cout << "Current Balance: $" << std::fixed << std::setprecision(2) << balance << std::endl;
    }

    // Save account data to file
    virtual void saveToFile(std::ofstream& file) const {
        file << "BASIC," << accountHolderName << "," << accountNumber << "," << balance << std::endl;
    }
};

// Static member initialization
int Account::totalAccounts = 0;

// Derived class: Savings Account
class SavingsAccount : public Account {
private:
    double interestRate;
    int withdrawalLimit;
    int withdrawalCount;

public:
    SavingsAccount(const std::string& name, const std::string& accNum, 
                   double initialBalance, double rate = 0.03) 
        : Account(name, accNum, initialBalance), interestRate(rate), 
          withdrawalLimit(5), withdrawalCount(0) {
        std::cout << "Savings Account created with " << (rate * 100) << "% interest rate" << std::endl;
    }

    void applyInterest() {
        double interest = balance * interestRate;
        balance += interest;
        std::cout << "Interest of $" << std::fixed << std::setprecision(2) 
                  << interest << " applied to account " << accountNumber << std::endl;
    }

    bool withdraw(double amount) override {
        if (withdrawalCount >= withdrawalLimit) {
            std::cout << "Monthly withdrawal limit reached!" << std::endl;
            return false;
        }
        if (Account::withdraw(amount)) {
            withdrawalCount++;
            return true;
        }
        return false;
    }

    void resetWithdrawalCount() { withdrawalCount = 0; }

    void displayAccountInfo() const override {
        Account::displayAccountInfo();
        std::cout << "Account Type: Savings" << std::endl;
        std::cout << "Interest Rate: " << (interestRate * 100) << "%" << std::endl;
        std::cout << "Withdrawals this month: " << withdrawalCount << "/" << withdrawalLimit << std::endl;
    }

    void saveToFile(std::ofstream& file) const override {
        file << "SAVINGS," << accountHolderName << "," << accountNumber << "," 
             << balance << "," << interestRate << "," << withdrawalCount << std::endl;
    }
};

// Derived class: Current Account
class CurrentAccount : public Account {
private:
    double overdraftLimit;

public:
    CurrentAccount(const std::string& name, const std::string& accNum, 
                   double initialBalance, double overdraft = 1000.0) 
        : Account(name, accNum, initialBalance), overdraftLimit(overdraft) {
        std::cout << "Current Account created with $" << overdraft << " overdraft limit" << std::endl;
    }

    bool withdraw(double amount) override {
        if (amount <= 0) {
            throw std::invalid_argument("Withdrawal amount must be positive");
        }
        if (amount > (balance + overdraftLimit)) {
            std::cout << "Exceeds overdraft limit! Available: $" 
                      << std::fixed << std::setprecision(2) << (balance + overdraftLimit) << std::endl;
            return false;
        }
        balance -= amount;
        std::cout << "Withdrawn $" << std::fixed << std::setprecision(2) << amount 
                  << " from account " << accountNumber << std::endl;
        if (balance < 0) {
            std::cout << "Account is now overdrawn by $" 
                      << std::fixed << std::setprecision(2) << (-balance) << std::endl;
        }
        return true;
    }

    void displayAccountInfo() const override {
        Account::displayAccountInfo();
        std::cout << "Account Type: Current" << std::endl;
        std::cout << "Overdraft Limit: $" << std::fixed << std::setprecision(2) << overdraftLimit << std::endl;
        if (balance < 0) {
            std::cout << "Account Status: OVERDRAWN" << std::endl;
        }
    }

    void saveToFile(std::ofstream& file) const override {
        file << "CURRENT," << accountHolderName << "," << accountNumber << "," 
             << balance << "," << overdraftLimit << std::endl;
    }
};

// Bank Management System class
class BankSystem {
private:
    std::vector<Account*> accounts;
    std::string bankName;

public:
    BankSystem(const std::string& name) : bankName(name) {
        std::cout << "=== Welcome to " << bankName << " ===" << std::endl;
    }

    ~BankSystem() {
        // Clean up dynamically allocated accounts
        for (Account* acc : accounts) {
            delete acc;
        }
    }

    void createBasicAccount() {
        std::string name, accNum;
        double initialBalance;

        std::cout << "\n=== Create New Basic Account ===" << std::endl;
        std::cout << "Enter account holder name: ";
        std::cin.ignore();
        std::getline(std::cin, name);
        std::cout << "Enter account number: ";
        std::cin >> accNum;
        std::cout << "Enter initial balance: $";
        std::cin >> initialBalance;

        try {
            Account* newAccount = new Account(name, accNum, initialBalance);
            accounts.push_back(newAccount);
        } catch (const std::exception& e) {
            std::cout << "Error creating account: " << e.what() << std::endl;
        }
    }

    void createSavingsAccount() {
        std::string name, accNum;
        double initialBalance, interestRate;

        std::cout << "\n=== Create New Savings Account ===" << std::endl;
        std::cout << "Enter account holder name: ";
        std::cin.ignore();
        std::getline(std::cin, name);
        std::cout << "Enter account number: ";
        std::cin >> accNum;
        std::cout << "Enter initial balance: $";
        std::cin >> initialBalance;
        std::cout << "Enter interest rate (as decimal, e.g., 0.03 for 3%): ";
        std::cin >> interestRate;

        try {
            Account* newAccount = new SavingsAccount(name, accNum, initialBalance, interestRate);
            accounts.push_back(newAccount);
        } catch (const std::exception& e) {
            std::cout << "Error creating account: " << e.what() << std::endl;
        }
    }

    void createCurrentAccount() {
        std::string name, accNum;
        double initialBalance, overdraftLimit;

        std::cout << "\n=== Create New Current Account ===" << std::endl;
        std::cout << "Enter account holder name: ";
        std::cin.ignore();
        std::getline(std::cin, name);
        std::cout << "Enter account number: ";
        std::cin >> accNum;
        std::cout << "Enter initial balance: $";
        std::cin >> initialBalance;
        std::cout << "Enter overdraft limit: $";
        std::cin >> overdraftLimit;

        try {
            Account* newAccount = new CurrentAccount(name, accNum, initialBalance, overdraftLimit);
            accounts.push_back(newAccount);
        } catch (const std::exception& e) {
            std::cout << "Error creating account: " << e.what() << std::endl;
        }
    }

    Account* findAccount(const std::string& accNum) {
        auto it = std::find_if(accounts.begin(), accounts.end(),
            [&accNum](Account* acc) { return acc->getAccountNumber() == accNum; });
        return (it != accounts.end()) ? *it : nullptr;
    }

    void performDeposit() {
        std::string accNum;
        double amount;

        std::cout << "\n=== Deposit Money ===" << std::endl;
        std::cout << "Enter account number: ";
        std::cin >> accNum;
        std::cout << "Enter deposit amount: $";
        std::cin >> amount;

        Account* account = findAccount(accNum);
        if (account) {
            try {
                account->deposit(amount);
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
            }
        } else {
            std::cout << "Account not found!" << std::endl;
        }
    }

    void performWithdrawal() {
        std::string accNum;
        double amount;

        std::cout << "\n=== Withdraw Money ===" << std::endl;
        std::cout << "Enter account number: ";
        std::cin >> accNum;
        std::cout << "Enter withdrawal amount: $";
        std::cin >> amount;

        Account* account = findAccount(accNum);
        if (account) {
            try {
                account->withdraw(amount);
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
            }
        } else {
            std::cout << "Account not found!" << std::endl;
        }
    }

    void checkBalance() {
        std::string accNum;

        std::cout << "\n=== Balance Inquiry ===" << std::endl;
        std::cout << "Enter account number: ";
        std::cin >> accNum;

        Account* account = findAccount(accNum);
        if (account) {
            account->displayAccountInfo();
        } else {
            std::cout << "Account not found!" << std::endl;
        }
    }

    void displayAllAccounts() {
        if (accounts.empty()) {
            std::cout << "No accounts found!" << std::endl;
            return;
        }

        std::cout << "\n=== All Accounts ===" << std::endl;
        for (Account* account : accounts) {
            account->displayAccountInfo();
            std::cout << std::endl;
        }
    }

    void saveAllAccountsToFile() {
        std::ofstream file("bank_accounts.txt");
        if (!file.is_open()) {
            std::cout << "Error: Could not open file for writing!" << std::endl;
            return;
        }

        file << "# Bank Account Data" << std::endl;
        file << "# Format: AccountType,Name,AccountNumber,Balance,Additional..." << std::endl;
        
        for (Account* account : accounts) {
            account->saveToFile(file);
        }

        file.close();
        std::cout << "All account data saved to 'bank_accounts.txt'" << std::endl;
    }

    void displayBankStats() {
        std::cout << "\n=== Bank Statistics ===" << std::endl;
        std::cout << "Bank Name: " << bankName << std::endl;
        std::cout << "Total Accounts: " << Account::getTotalAccounts() << std::endl;
        
        double totalBalance = 0;
        for (Account* account : accounts) {
            totalBalance += account->getBalance();
        }
        std::cout << "Total Bank Balance: $" << std::fixed << std::setprecision(2) << totalBalance << std::endl;
    }

    void showMenu() {
        std::cout << "\n=== " << bankName << " - Main Menu ===" << std::endl;
        std::cout << "1. Create Basic Account" << std::endl;
        std::cout << "2. Create Savings Account" << std::endl;
        std::cout << "3. Create Current Account" << std::endl;
        std::cout << "4. Deposit Money" << std::endl;
        std::cout << "5. Withdraw Money" << std::endl;
        std::cout << "6. Check Balance" << std::endl;
        std::cout << "7. Display All Accounts" << std::endl;
        std::cout << "8. Save Data to File" << std::endl;
        std::cout << "9. Bank Statistics" << std::endl;
        std::cout << "0. Exit" << std::endl;
        std::cout << "Enter your choice: ";
    }

    void run() {
        int choice;
        do {
            showMenu();
            std::cin >> choice;

            try {
                switch (choice) {
                    case 1: createBasicAccount(); break;
                    case 2: createSavingsAccount(); break;
                    case 3: createCurrentAccount(); break;
                    case 4: performDeposit(); break;
                    case 5: performWithdrawal(); break;
                    case 6: checkBalance(); break;
                    case 7: displayAllAccounts(); break;
                    case 8: saveAllAccountsToFile(); break;
                    case 9: displayBankStats(); break;
                    case 0: std::cout << "Thank you for using " << bankName << "!" << std::endl; break;
                    default: std::cout << "Invalid choice! Please try again." << std::endl;
                }
            } catch (const std::exception& e) {
                std::cout << "An error occurred: " << e.what() << std::endl;
            }

        } while (choice != 0);
    }
};

// Main function
int main() {
    try {
        BankSystem bank("Modern Banking System");
        bank.run();
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}