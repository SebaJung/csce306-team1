// CSCE 306
// Cole Lesmeister
// Savings.h

/*
Savings Class– 
Manages savings balances, deposits, withdrawals, and interest calculations 
*/

#ifndef SAVINGS_H
#define SAVINGS_H

#include "BankAccount.h"
#include "Interest.h"

class Savings : public BankAccount   // Savings IS a BankAccount
{
    private:
        double balance_;
        Interest interest_; 
        // Savings HAS an Interest object to perform interest calculations
    
    public:
        Savings(const std::string &owner, 
            int pin, 
            int accNum, 
            double balance);

        // BankAccount functions
        // Override makes the compiler check if there really is a function like that to use
        double getBalance() const override;    
        std::string getAccountType() const override;

        // --------------------------------
        // Basic Operations
        // Returns true on successfull transaction, false otherwise
        bool deposit(double amount);
        bool withdraw(double amount); 
    
        
        // --------------------------------
        // Interest Calculations
        double calculateInterest() const;
        void applyInterest();

};

#endif
