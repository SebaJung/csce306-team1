// CSCE 306
// Cole Lesmeister
// Savings.cpp

#include "Savings.h"

Savings::Savings(const std::string &owner,
                int pin, 
                int accNum, 
                double balance) 
    : BankAccount(owner, pin, accNum),
    balance_(balance),
    interest_()

{}

// ---------------------------------------------------------
// BankAccount Overridden Functions
// Returns a double type value of the account's current balance
// Getter function
double Savings::getBalance() const
{   return balance_;    }

//Getter function for the acc type
std::string Savings::getAccountType() const
{   return "Savings";   }

// ---------------------------------------------------------
// Basic Operations
// Returns true on successfull transaction, false otherwise
bool Savings::deposit(double amount) {
    if (amount <= 0) {
        return false;
    }
    balance_ += amount;
    return true;
}

bool Savings::withdraw(double amount) {
    if ((amount <= 0) || (amount > balance_)) {
        return false;
    }
    balance_ -= amount;
    return true;
}
    
        
// ---------------------------------------------------------
// Interest Calculations

// Calculates the interest amount
double Savings::calculateInterest() const
{   return interest_.calculateSavingsInterest(balance_);    }

// Applies the interest to the acc balance
void Savings::applyInterest()
{   balance_ += calculateInterest();    }
