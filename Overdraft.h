// CSCE 306
// Matthew Josupait
// Overdraft.h

#ifndef OVERDRAFT_H
#define OVERDRAFT_H

#include <string>
#include <iostream>

// Base class representing a bank account.

// Stores informtion shared by checking, savings, and credit accounts.
// This includes owner name, PIN, and account number.
class Overdraft
{
private:
    double overdraftLimit = 200; //subject to change
    double overdraftFee = 25; //subject to change

public:

    Overdraft(double overdraftLimit, double overdraftFee);

    const double& getOverdraftLimit() const;
    const double& getOverdraftFee() const;

    bool canWithdraw(double balance, double amount);

    
    
};

#endif