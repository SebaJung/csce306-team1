// CSCE 306
// Mason Skoglund
// Bank.cpp

#include "Bank.h"
#include <iostream>
#include <utility>

// Initialize an empty bank with a starting account number of 1001.
// The account vector is initially empty.
Bank::Bank()
    : nextAccountNumber_(1001)
{
}

// Return next available account number and increments
// the counter so future accounts get different numbers.
int Bank::generateAccountNumber()
{
    return nextAccountNumber_++;
}

// Transfers ownership of an account to the bank after verifiying
// that the account is valid and its account number its unique.
// Returns true if the account was successfully added.
bool Bank::addAccount(std::unique_ptr<BankAccount> account)
{
    if (!account || findAccount(account->getAccountNumber()))
    {
        return false;
    }

    accounts_.push_back(std::move(account));
    return true;
}

// Searches the bank's collection for a matching account number.
// Returns a non-owning pointer to the account if found,
// or nullptr if no matching account exists.
BankAccount *Bank::findAccount(int accountNumber) const
{
    for (const auto &account : accounts_)
    {
        if (account->getAccountNumber() == accountNumber)
        {
            return account.get();
        }
    }
    return nullptr;
}

// Locates an account and verifies the entered PIN.
// Returns a non-owning pointer if authentication succeeds,
// or nullptr if the account number or PIN is incorrect.
BankAccount *Bank::authenticate(int accountNumber, int pin) const
{
    BankAccount *account = findAccount(accountNumber);

    if (account && account->getPin(pin))
    {
        return account;
    }

    return nullptr;
}

// Displays the account number, owner, and type of every
// account registered with the bank without exposing PINs
// or account balances.
void Bank::displayAccounts() const
{
    if (accounts_.empty())
    {
        std::cout << "No accounts registered.\n";
        return;
    }

    std::cout << "\nRegistered Accounts\n";
    std::cout << "-------------------\n";

    for (const auto &account : accounts_)
    {
        std::cout << "Account Number: " << account->getAccountNumber() << '\n';
        std::cout << "Owner: " << account->getOwner() << '\n';
        std::cout << "Account Type: " << account->getAccountType() << "\n\n";
    }
}

// Return total number of accounts registered
std::size_t Bank::getAccountCount() const {
    return accounts_.size();
}