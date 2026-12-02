// CSCE 306
// Mason Skoglund
// BankAccount.cpp

#include "BankAccount.h"
#include <string>

// Initialize the information shared by all acccount types
// Derived accounts use this constructor to establish
// owner name, PIN, and account num.
BankAccount::BankAccount(const std::string &owner, int pin, int accountNumber)
    : owner_(owner),
      pin_(pin),
      accountNumber_(accountNumber)
{
}

// Return a const reference to owners name,
// avoids unnecessary copying and prevents modification
const std::string &BankAccount::getOwner() const
{
    return owner_;
}

// Return account number, so interface
// can locate and identify accounts
int BankAccount::getAccountNumber() const
{
    return accountNumber_;
}

// Verify entered PIN against stored PIN
//  Return true if they match and false if otherwise
//  allows authentication without exposing stored PIN
bool BankAccount::getPin(int pin) const
{
    return pin_ == pin;
}