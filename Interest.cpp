// CSCE 306
// Matthew Josupait
// Interest.cpp
#include "Interest.h"
#include <string>


const double& Interest::getSavingsRate() const {
    return savingsRate_;
}

const double& Interest::getCreditRate() const {
    return creditRate_;
}

double Interest::calculateSavingsInterest(double balance) const {
    return (balance * savingsRate_) / 12; // Gives monthly interest
}

double Interest::calculateCreditInterest(double balance) const {
    return (balance * creditRate_) / 12; //Gives monthly interest
}