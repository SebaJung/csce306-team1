// CSCE 306
// Matthew Josupait
// Overdraft.h

#ifndef OVERDRAFT_H
#define OVERDRAFT_H

// Represents an overdraft feature for the Checkings Account
// Allows for overdraft limits, available overdraft, and overdraft fees
class Overdraft
{
private:
    const double overdraftLimit_ = 200; // Limit below zero user can spend
    const double overdraftFee_ = 25; // Fee charged for when using overdraft
    bool feeApplied_; // Tracks whether the overdraft fee has been charged


public:

    
    Overdraft(double overdraftLimit, double overdraftFee); // Constructor for Overdraft objects

    double getOverdraftLimit() const; // Returns max overdraft limit
    double getOverdraftFee() const;   // Returns fee charged for overdraft
    double getOverdraftUsed(double balance) const; // Returns curent overdraft amount being used
    double getAvailableOverdraft(double balance) const; // Returns current remaining overdraft available
    
    bool isFeeApplied() const; // Checks if overdraft fee has been applied
    void resetFee(); // Resets overdraft fee status for when balance is back to not negative
    bool canWithdraw(double balance, double amount) const; // Checks if user can withdraw certain amount from account and the overdraft account
    void applyOverdraftFee(double& balance); // Applies the overdraft fee if balance becomes negative

};

#endif