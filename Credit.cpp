// CSCE 306
// Sebastian Jung
// ATM Final Project

#include "Credit.h"
#include <string>
#include <iostream>

// Constructor
Credit::Credit(const std::string &owner, 
    int pin, 
    int accountNumber,
    double creditBalance_)

    : BankAccount(owner, pin, accountNumber), 
      creditLimit_(creditLimit), 
      creditBalance_(creditBalance),
      interestRate_(creditRate) {}

double Credit::getCreditLimit() const {return creditLimit_;}

double Credit::getCreditBalance() const {return creditBalance_;}

std::string Credit::getAccountType() const {return "Credit";}

void Credit::charge(double amount) {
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
    std::cout << "Enter Pin: " << std::endl;
    std::cin >> pinEntry;

    if(pin != pinEntry) 
    {
        std::cout << "Incorrect Pin!" << std::endl;
    }
    else{
        creditBalance_ -= amount;
        std::cout << "Payment: " << amount << std::endl;
        std::cout << "Balance: " << creditBalance_ << std::endl;
        std::cout << "Remaining Credit: " << creditLimit_ - creditBalance_ << std::endl;
    }
}