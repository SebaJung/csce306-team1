// CSCE 306
// Mason Skoglund, Sebastian Jung, Matt Josupait,
// Brandon Paasch, Cole Lesmeister
// ATM.cpp

// ATM interface for our banking simulator.

#include "Bank.h"
#include "Checking.h"
#include "Savings.h"
#include "Credit.h"
#include <utility>
#include <cmath>
#include <sstream>
#include <iostream>
#include <limits>
#include <string>
#include <iomanip>

/*
// Temporary derived class used to test the ATM interface.
// Remove this class after integrating the actual account types.
class TestAccount : public BankAccount
{
private:
    double balance_;

public:
    TestAccount(const std::string &owner, int pin,
                int accountNumber, double balance)
        : BankAccount(owner, pin, accountNumber),
          balance_(balance)
    {
    }

    double getBalance() const override
    {
        return balance_;
    }

    std::string getAccountType() const override
    {
        return "Test Account";
    }
}; */

// Read an integer from the user. rejects invalid input.
// Continues prompting until a valid int is entered.
// Retur false if input stream is closed.
bool readInt(int &value)
{
    while (!(std::cin >> value))
    {
        if (std::cin.eof() || std::cin.bad())
        {
            return false;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Please enter an integer: ";
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    return true;
}

// Collects and validates a four-digit PIN.
// Allows leading zeros while storing the PIN as an integer.
// Returns false if the input stream is closed.
bool readPin(int &pin)
{
    std::string input;

    while (std::getline(std::cin, input))
    {

        // Ensures the PIN contains exactly four numeric digits.
        if (input.length() == 4 &&
            input.find_first_not_of("0123456789") == std::string::npos)
        {

            // Converts the validated PIN to an integer.
            pin = std::stoi(input);
            return true;
        }

        std::cout << "Invalid PIN. Enter a four-digit PIN: ";
    }

    return false;
}

// Collects and validates a monetary value.
// Rejects nonnumeric input and negative amounts.
// Returns false if the input stream is closed.
bool readDouble(double &value)
{
    std::string input;

    while (std::getline(std::cin, input))
    {
        std::istringstream stream(input);
        char extra;

        // Ensures the input contains a valid monetary amount.
        if (stream >> value && !(stream >> extra) &&
            std::isfinite(value) && value >= 0)
        {
            return true;
        }

        std::cout << "Invalid amount. Please enter a valid amount: ";
    }

    return false;
}

// Display main menu and avaialable banking operations.
void displayMainMenu()
{
    std::cout << "\n===========================\n";
    std::cout << "      Bank & ATM Sytem\n";
    std::cout << "===========================\n";
    std::cout << "1. Create an Account\n";
    std::cout << "2. Access an Account\n";
    std::cout << "3. Display all accounts\n";
    std::cout << "4. Exit\n";
    std::cout << "\nEnter your choice: ";
}

// Collects account information and constructs the selected
// account type before transferring ownership to the bank.
void createAccount(Bank &bank)
{
    std::string owner;
    int pin;
    int accountType;
    double balance;

    std::cout << "\n===== Create an Account =====\n";

    // Collects the owner's full name.
    std::cout << "Enter owner's name: ";
    std::getline(std::cin, owner);

    if (owner.empty())
    {
        std::cout << "Owner name cannot be empty.\n";
        return;
    }

    // Collects and validates the account PIN.
    std::cout << "Enter a four-digit PIN: ";
    if (!readPin(pin))
    {
        return;
    }

    // Displays the available account types.
    std::cout << "\nSelect an account type:\n";
    std::cout << "1. Checking\n";
    std::cout << "2. Savings\n";
    std::cout << "3. Credit\n";
    std::cout << "\nEnter your choice: ";

    if (!readInt(accountType))
    {
        return;
    }

    // Ensures the selected account type is valid.
    while (accountType < 1 || accountType > 3)
    {
        std::cout << "Invalid account type. Please select 1-3: ";

        if (!readInt(accountType))
        {
            return;
        }
    }

    // Collects the initial credit account balance.
    if (accountType == 3)
    {
        balance = 0.0;
    }
    else
    {
        std::cout << "Enter initial deposit: $";
        if (!readDouble(balance))
        {
            return;
        }
    }

    // Generates a unique account number.
    int accountNumber = bank.generateAccountNumber();

    // Stores the derived account through a base class pointer.
    std::unique_ptr<BankAccount> account;

    // Constructs the selected derived account.
    switch (accountType)
    {
    case 1:
        account = std::make_unique<Checking>(
            owner, pin, accountNumber, balance);
        break;

    case 2:
        account = std::make_unique<Savings>(
            owner, pin, accountNumber, balance);
        break;

    case 3:
        // Create credit account with a $1000 limit
        account = std::make_unique<Credit>(
            owner, pin, accountNumber, 1000.0, balance);
        break;
    }

    // Retrieves the account type before transferring ownership.
    std::string type = account->getAccountType();

    // Transfers ownership of the account to the bank.
    if (bank.addAccount(std::move(account)))
    {
        std::cout << "\n===== Account Created Successfully =====\n";
        std::cout << "Owner: " << owner << '\n';
        std::cout << "Account Type: " << type << '\n';
        std::cout << "Account Number: " << accountNumber << '\n';
        std::cout << "Initial Balance: $"
                  << std::fixed << std::setprecision(2)
                  << balance << '\n';

        // Display limit for new credit accounts
        if (accountType == 3)
        {
            std::cout << "Credit limit: $1000.00\n";
        }

        std::cout << "\nPlease retain your account number.\n";
    }
    else
    {
        std::cout << "\nAccount creation failed.\n";
    }
}

// Display available operation for authenticated
// account, including transactions and logout.
void displayAccountMenu(const BankAccount &account)
{
    std::cout << "\n===========================\n";
    std::cout << "     Account Menu\n";
    std::cout << "===========================\n";
    std::cout << "Owner: " << account.getOwner() << '\n';
    std::cout << "Account Number: " << account.getAccountNumber() << '\n';
    std::cout << "Account Type: " << account.getAccountType() << '\n';

    std::cout << "\n1. View balance\n";

    // Display transactions options based on account type.
    if (account.getAccountType() == "Credit")
    {
        std::cout << "2. Make payment\n";
        std::cout << "3. Make charge\n";
    }
    else
    {
        std::cout << "2. Deposit\n";
        std::cout << "3. Withdraw\n";
    }
    std::cout << "4. Logout\n";

    // Display interest operations for savings and credit accounts
    if (account.getAccountType() == "Savings" || account.getAccountType() == "Credit")
    {
        std::cout << "5. Calculate monthly interest\n";
        std::cout << "6. Apply monthly interest\n";
    }

    // Allow credit acount owners to view available credit
    if (account.getAccountType() == "Credit")
    {
        std::cout << "7. View available credit\n";
    }
    std::cout << "\nEnter your choice: ";
}

// Collects a deposit amount and executes the transaction
// using the appropriate derived account implementation.
void depositFunds(BankAccount &account)
{
    double amount;
    bool success = false;

    std::cout << "Enter deposit amount: $";

    if (!readDouble(amount))
    {
        return;
    }

    // Determines the derived account type.
    if (auto *checking = dynamic_cast<Checking *>(&account))
    {
        success = checking->deposit(amount);
    }
    else if (auto *savings = dynamic_cast<Savings *>(&account))
    {
        success = savings->deposit(amount);
    }

    // Displays the transaction result.
    if (success)
    {
        std::cout << "\nDeposit successful.\n";
        std::cout << "New balance: $"
                  << std::fixed << std::setprecision(2)
                  << account.getBalance() << '\n';
    }
    else
    {
        std::cout << "\nDeposit unsuccessful.\n";
    }
}

// Collects a withdrawal amount and executes the transaction
// according to the rules of the derived account.
void withdrawFunds(BankAccount &account)
{
    double amount;
    bool success = false;

    std::cout << "Enter withdrawal amount: $";

    if (!readDouble(amount))
    {
        return;
    }

    // Determines the derived account type.
    if (auto *checking = dynamic_cast<Checking *>(&account))
    {
        success = checking->withdraw(amount);
    }
    else if (auto *savings = dynamic_cast<Savings *>(&account))
    {
        success = savings->withdraw(amount);
    }

    // Displays the transaction result.
    if (success)
    {
        std::cout << "\nWithdrawal successful.\n";
        std::cout << "New balance: $"
                  << std::fixed << std::setprecision(2)
                  << account.getBalance() << '\n';
    }
    else
    {
        std::cout << "\nWithdrawal unsuccessful.\n";
        std::cout << "Invalid amount or insufficient funds.\n";
    }
}

// Collects a payment amount and reduces the outstanding
// balance of a credit account.
void makeCreditPayment(Credit &account)
{
    double amount;

    std::cout << "Enter payment amount: $";

    if (!readDouble(amount))
    {
        return;
    }

    account.makePayment(amount);
}

// Collects a charge amount and processes the transaction
// according to the account's available credit.
void makeCreditCharge(Credit &account)
{
    double amount;

    std::cout << "Enter charge amount: $";

    if (!readDouble(amount))
    {
        return;
    }

    account.charge(amount);
}

// Manages the operations available to an authenticated account.
// Continues displaying the account menu until the user logs out.
void accountMenu(BankAccount &account)
{
    int choice = 0;

    do
    {
        displayAccountMenu(account);

        // Collects and validates the user's menu selection.
        if (!readInt(choice))
        {
            return;
        }

        // Executes the selected account operation.
        switch (choice)
        {
        case 1:
            // Displays the account balance using standard currency formatting.
            std::cout << "\nCurrent balance: $"
                      << std::fixed << std::setprecision(2)
                      << account.getBalance() << '\n';
            break;

        case 2:
            // Process a payment or deposit based on account type
            if (auto *credit = dynamic_cast<Credit *>(&account))
            {
                makeCreditPayment(*credit);
            }
            else
            {
                depositFunds(account);
            }
            break;

        case 3:
            // Process a charge or withdrawal based on account type
            if (auto *credit = dynamic_cast<Credit *>(&account))
            {
                makeCreditCharge(*credit);
            }
            else
            {
                withdrawFunds(account);
            }
            break;

        case 4:
            std::cout << "\nSuccessfully logged out.\n";
            break;

        case 5:
            // Calculate interest without modifying the balance.
            if (auto *savings = dynamic_cast<Savings *>(&account))
            {
                std::cout << "\nMonthly interest: $"
                          << std::fixed << std::setprecision(2)
                          << savings->calculateInterest() << "\n";
            }
            else if (auto *credit = dynamic_cast<Credit *>(&account))
            {
                std::cout << "\nMonthly interest: $"
                          << std::fixed << std::setprecision(2) << credit->calculateInterest() << "\n";
            }
            else
            {
                std::cout << "\nInvalid selection.\n";
            }
            break;

        case 6:
            // Apply interest to savings balance
            if (auto *savings = dynamic_cast<Savings *>(&account))
            {
                savings->applyInterest();

                std::cout << "\nInterest successfully applied.\n";
                std::cout << "New balance: $" << std::fixed << std::setprecision(2)
                          << savings->getBalance() << "\n";
            }
            else if (auto *credit = dynamic_cast<Credit *>(&account))
            {
                credit->applyInterest();

                std::cout << "\nInterest successfully applied.\n";
                std::cout << "New balance: $" << std::fixed << std::setprecision(2) << credit->getBalance() << "\n";
            }
            else
            {
                std::cout << "\nInvalid selection.\n";
            }
            break;

        case 7:
            if (auto *credit = dynamic_cast<Credit *>(&account))
            {
                std::cout << std::fixed << std::setprecision(2);
                std::cout << "\nCredit limit: $" << credit->getCreditLimit() << "\n";
                std::cout << "Outstanding balance: $" << credit->getBalance() << "\n";
                std::cout << "Available credit: $" << credit->getCreditLimit() - credit->getBalance() << "\n";
            }
            else
            {
                std::cout << "\nInvalid seleciton.\n";
            }
            break;

        default:
            std::cout << "\nInvalid selection. Please try again.\n";
            break;
        }

    } while (choice != 4);
}

// Collect account number and PIN
// before granting access to a bank account.
void accessAccount(const Bank &bank)
{
    int accountNumber;
    int pin;

    std::cout << "\n===== Access an Account =====\n";

    // Collects number used to locate account.
    std::cout << "Enter account number: ";

    if (!readInt(accountNumber))
    {
        return;
    }

    // Verify that account number exists before prompting for pin
    if (!bank.findAccount(accountNumber))
    {
        std::cout << "\nAccount not found.\n";
        return;
    }
    // Collect PIN used to authenticate account.
    std::cout << "Enter PIN: ";

    if (!readPin(pin))
    {
        return;
    }

    // Locate account and verify PIN
    BankAccount *account = bank.authenticate(accountNumber, pin);

    // Deny access if account num or PIN is incorrect
    if (!account)
    {
        std::cout << "\nInvalid account number or PIN.\n";
        return;
    }

    // Confirm successfull authentication and welcome owner.
    std::cout << "\nAuthentication successful.\n";
    std::cout << "Welcome, " << account->getOwner() << "!\n";
    // Opens the account menu after successful authentication.
    accountMenu(*account);
}

int main()
{
    // Create a Bank object to manage accounts
    Bank bank;

    /*
    // Temporary account used to test ATM functionality.
    // Disable after integrating the actual account classes.
    bank.addAccount(std::make_unique<TestAccount>(
        "John Smith", 1234, bank.generateAccountNumber(), 500.0)); */

    // Store user menu selection.
    int choice = 0;

    // Continue displaying menu until exit is selected.
    do
    {
        displayMainMenu();
        // Read menu selection and exit if input is unavailable.
        if (!readInt(choice))
        {
            break;
        }

        // Execute selected bank operation
        switch (choice)
        {
        case 1:
            createAccount(bank);
            break;
        case 2:
            accessAccount(bank);
            break;
        case 3:
            bank.displayAccounts();
            break;
        case 4:
            break;
        default:
            std::cout << "\nInvalid selection. Please try again.\n";
            break;
        }
    } while (choice != 4); // close do-while loop

    std::cout << "Thank you, Goodbye!\n";

    return 0;
}