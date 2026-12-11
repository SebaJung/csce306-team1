// CSCE 306
// Matthew Josupait
// Overdraft.cpp

#include "Overdraft.h"


//Initializes the limit, fee, and the fee status
Overdraft::Overdraft(double limit, double fee) : overdraftLimit(limit), overdraftFee(fee), feeApplied(false) {}

// Returns the maximum amount the account can go below zero
double Overdraft::getOverdraftLimit() const {
    return overdraftLimit;
}

// Returns the amount charged when overdraft occurs
double Overdraft::getOverdraftFee() const {
    return overdraftFee;
}

// Returns the amount of overdraft being currently used
double Overdraft::getOverdraftUsed(double balance) const {
    if(balance < 0) {
        return -balance; // Returns a positive value for easy understanding
    }
    return 0; //If user's balance is zero or more means no overdraft currently being used
}

// Returns the amount of overdraft currently still available to use
double Overdraft::getAvailableOverdraft(double balance) const {
    return overdraftLimit - getOverdraftUsed(balance); //Takes the limit and subtracts the overdraft amount being currently used
}

// Returns if overdraft fee has been applied 
bool Overdraft::isFeeApplied() const {
    return feeApplied;
}

// Resets the fee when account is no longer using overdraft
void Overdraft::resetFee() {
    feeApplied = false;
}

// Returns if user can withdraw amount by checking the status of overdraft
bool Overdraft::canWithdraw(double balance, double amount) const {
    double newBalance = balance - amount; // Calculates balance after withdrawal

    if(newBalance < 0 && feeApplied == false) // Checks for if overdraft fee needs to be charged
    {
        newBalance = newBalance - overdraftFee;
    }

    return newBalance >= -overdraftLimit; // Returns if new balance after withdrawal exceeds overdraft limit or not
}

// Applies overdraft fee and charges balance 
void Overdraft::applyOverdraftFee(double& balance) { 
    if (feeApplied == false) // Checks if fee has already been applied 
    {
        balance = balance - overdraftFee; // Charges user's balance if not applied 
        feeApplied = true; // Changes to that the fee has been applied
    }
}