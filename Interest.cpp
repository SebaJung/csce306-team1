// CSCE 306
// Matthew Josupait
// BankAccount.cpp

#include "Interest.h"
#include <string>


const double& Interest::getSavingsRate() const {
    return savingsRate;
}

const double& Interest::getCreditRate() const {
    return creditRate;
}

double Interest::calculateSavingsInterest(double balance) const {
    return (balance * savingsRate) / 12; // Gives monthly interest
}

double Interest::calculateCreditInterest(double balance) const {
    return (balance * creditRate) / 12; //Gives monthly interest
}