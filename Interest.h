// CSCE 306
// Matthew Josupait
// Interest.h

#ifndef INTEREST_H
#define INTEREST_H

#include <string>
#include <iostream>


// Used to allow accounts to have interest while being able to view the rates as well
class Interest
{
private:
    const double savingsRate_ = 0.04; // 4% APY rate for savings account
    const double creditRate_ = 0.22;  // 22% APR rate for credit account


public:
    // Simply returns rate for user to see but not modify
    const double& getSavingsRate() const;
    const double& getCreditRate() const;

    // Multiplies balance by respective rate
    double calculateSavingsInterest(double balance) const; 
    double calculateCreditInterest(double balance) const;
};

#endif