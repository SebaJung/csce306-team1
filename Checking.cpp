// CSCE 306
// Brandon Paasch
// Checking.cpp

#include "Checking.h"

// ---------------------------------------------------------
// Constructor
Checking::Checking(const std::string &owner,
                   int pin,
                   int accNum,
                   double balance)
    : BankAccount(owner, pin, accNum),
      balance_(balance),
      overdraft_(200, 25)
{}

// ---------------------------------------------------------
// BankAccount Overridden Functions
// Returns a double type value of the account's current balance
double Checking::getBalance() const
{
    return balance_;
}

// Getter function for the account type
std::string Checking::getAccountType() const
{
    return "Checking";
}

// ---------------------------------------------------------
// Basic Operations

// Deposits money into the checking account
bool Checking::deposit(double amount)
{
    if (amount <= 0) {
        return false;
    }

    balance_ += amount;

    // Resets overdraft fee if balance is no longer negative
    if (balance_ >= 0) {
        overdraft_.resetFee();
    }

    return true;
}

// Withdraws money from the checking account
// Returns true on successful transaction, false otherwise
bool Checking::withdraw(double amount)
{
    if (amount <= 0) {
        return false;
    }

    // Checks if withdrawal is within overdraft limit
    if (!overdraft_.canWithdraw(balance_, amount)) {
        return false;
    }

    balance_ -= amount;

    // Applies overdraft fee if balance becomes negative
    if (balance_ < 0) {
        overdraft_.applyOverdraftFee(balance_);
    }

    return true;
}
