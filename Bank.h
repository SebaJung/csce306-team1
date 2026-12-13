// CSCE 306
// Mason Skoglund
// Bank.h

#ifndef BANK_H
#define BANK_H

#include "BankAccount.h"
#include <memory>
#include <vector>
#include <cstddef>

// Represents a bank that manages a collection of accounts.

// Owns and manages Checking, Savings, and Credit accounts
// while providing functionality for account creation,
// account lookup and authentication
class Bank {
    private:
        // Store and owns all accounts registered with the bank.
        std::vector<std::unique_ptr<BankAccount>> accounts_;

        // Tracks the next available account number to prevent duplicates
        int nextAccountNumber_;

        public:
            // Initialize an empty bank and establish
            // first available account number.
            Bank();

            // Returns next available account number and advances
            // the counter to prevent reusing assigned nums.
            int generateAccountNumber();

            // Transfer ownership of an account to the bank.
            // Returns false if the account is invalid or already exists.
            bool addAccount(std::unique_ptr<BankAccount> account);

            // Searches for an account using its unique account number.
            // Return nullptr if the account can't be located.
            BankAccount* findAccount(int accountNumber) const;

            // Authenticate an account using its account number and PIN.
            // Return nullptr if the account does not exist or the PIN is incorrect.
            BankAccount* authenticate(int accountNumber, int pin) const;

            // Display the account number, owner, and type of each
            // account registered with the bank.
            void displayAccounts() const;

            // Return total number of accountrs registered with the bank.
            std::size_t getAccountCount() const;
};

#endif 
