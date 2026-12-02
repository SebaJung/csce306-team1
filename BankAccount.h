// CSCE 306
// Mason Skoglund
// BankAccount.h

#ifndef BANKACCOUNT_H
#define BANKACCOUNT_H

#include <string>
#include <iostream>

// Base class representing a bank account.

// Stores informtion shared by checking, savings, and credit accounts.
// This includes owner name, PIN, and account number.
class BankAccount
{
private:
    std::string owner_; // Name of account owner
    int pin_;           // Pin used for authentication
    int accountNumber_; // Unique identifier for the account.

public:
    // Initialize the account with owner name,
    // pin, and account number.
    BankAccount(const std::string &owner, int pin, int accountNumber);

    // Ensure derived accounts are propery destroyed when
    // accessed through a BankAccount pointer.
    virtual ~BankAccount() = default;

    // Return name of account owner without copying
    const std::string &getOwner() const;

    // Return account number
    int getAccountNumber() const;

    // Verify the entered PIN without exposing stored PIN
    // Return true if PIN matches
    bool getPin(int pin) const;

    // Return current balance
    virtual double getBalance() const = 0;

    // Identifies what type of account
    virtual std::string getAccountType() const = 0;
};

#endif