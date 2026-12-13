// CSCE 306
// Sebastian Jung
// ATM Final Project

#include "Credit.h"
#include "Interest.h"
#include <string>
#include <iostream>
#include <cmath>

// Constructor
Credit::Credit(const std::string &owner, 
    int pin, 
    int accountNumber,
    double creditLimit,
    double creditBalance)

    : BankAccount(owner, pin, accountNumber), 
      creditLimit_(creditLimit), 
      creditBalance_(creditBalance),
      interestRate_() {}

double Credit::getCreditLimit() const {return creditLimit_;}

double Credit::getCreditBalance() const {return creditBalance_;}

double Credit::getBalance() const {return getCreditBalance();}

std::string Credit::getAccountType() const {return "Credit";}

void Credit::charge(double amount) {

    if (!std::isfinite(amount) || amount <= 0) {
        std::cout << "Invalid charge amount!" << std::endl;
        return;
    }
    if(creditBalance_ + amount > creditLimit_) 
    {
        std::cout << "Charge Declined!" << std::endl;
        std::cout << "EVERYONE KNOWS YOU'RE BROKE" << std::endl;
    } 
    else
    {
        creditBalance_ += amount;

        std::cout << "Charge: " << amount << std::endl;
        std::cout << "Balance: " << creditBalance_ << std::endl;
        std::cout << "Remaining Credit: " << creditLimit_ - creditBalance_ << std::endl;
    }
}

void Credit::makePayment(double amount) 
{
    //Rejects invalid payments
    if(!std::isfinite(amount) || amount <= 0 || amount > creditBalance_)
    {
        std::cout << "Invalid payment amount!" << std::endl;
    }
    else{
        creditBalance_ -= amount;
        std::cout << "Payment: " << amount << std::endl;
        std::cout << "Balance: " << creditBalance_ << std::endl;
        std::cout << "Remaining Credit: " << creditLimit_ - creditBalance_ << std::endl;
    }
}

double Credit::calculateInterest() const {return interestRate_.calculateCreditInterest(creditBalance_);}

void Credit::applyInterest() {creditBalance_ += calculateInterest();}