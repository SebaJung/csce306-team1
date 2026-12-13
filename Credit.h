// CSCE 306
// Sebastian Jung
// ATM Final Project

#ifndef CREDIT_H
#define CREDIT_H

#include "BankAccount.h"
#include "Interest.h"
#include <string>
#include <iostream>

//Credit subclass inherits from BankAccount
class Credit : public BankAccount
{
    private:
        double creditLimit_;
        double creditBalance_;
        Interest interestRate_;

    public:
        Credit(const std::string &owner, 
            int pin, 
            int accountNumber,
            double creditLimit,
            double creditBalance_);


    double getCreditLimit() const;
    double getCreditBalance() const;
    double getBalance() const override;
    std::string getAccountType() const override;

    void charge(double amount);
    void makePayment(double amount);
    double calculateInterest() const;
    void applyInterest();
};


#endif