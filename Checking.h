
// CSCE 306
// Brandon Paasch 
// Checking.h

#ifndef CHECKING_H
#define CHECKING_H

#include "BankAccount.h"
#include "Overdraft.h"

// Checking Class–
// Manages checking balances, deposits, withdrawals, and overdraft functionality

class Checking : public BankAccount
{
private:
    double balance_;
    Overdraft overdraft_;

public:
    Checking(const std::string &owner,
             int pin,
             int accNum,
             double balance);

    // BankAccount functions
    double getBalance() const override;
    std::string getAccountType() const override;

    // --------------------------------
    // Basic Operations
    void deposit(double amount);
    bool withdraw(double amount);
};

#endif
