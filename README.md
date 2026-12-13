# csce306-team1

## Bank & ATM Simulation

### Project Overview

This project is a C++ Bank and ATM simulation developed for CSCE 306 - Object-Oriented Software Development at North Central College. The program allows users to create and manage bank accounts, authenticate using a PIN, and perform transactions based on their account type.

### Features

- Checking, Savings, and Credit accounts
- Automatic account number generation
- PIN-based authentication
- Account balance inquiries
- Deposits and withdrawals
- Credit charges and payments
- Interest calculation and application
- Overdraft protection and fees
- Input validation and error handling

### Class Structure

| Class       | Responsibility                                         |
| ----------- | ------------------------------------------------------ |
| BankAccount | Abstract base class for all account types              |
| Bank        | Manages accounts, account creation, and authentication |
| ATM         | Provides the user interface and handles transactions   |
| Checking    | Manages checking account transactions                  |
| Savings     | Manages savings account transactions                   |
| Credit      | Manages credit charges, payments, and limits           |
| Interest    | Calculates account interest                            |
| Overdraft   | Manages overdraft limits and fees                      |

### Object-Oriented Programming Concepts

- Encapsulation
- Abstraction
- Inheritance
- Runtime polymorphism
- Composition
- Smart pointers and dynamic memory management
- Virtual functions and function overriding

### Compilation and Execution

This project requires a C++17-compatible compiler.

Compile the program:

```bash
g++ -std=c++17 BankAccount.cpp Bank.cpp Checking.cpp Savings.cpp Interest.cpp Overdraft.cpp Credit.cpp ATM.cpp -o ATM.exe
```

Run the program on Windows:

```powershell
.\ATM.exe
```

### Testing

The project passed 55 functionality tests covering account creation, authentication, transactions, interest calculations, overdraft protection, and invalid input handling.

### Current Limitations

Account information is stored in memory and does not persist after the program closes.

### Contributors

- Brandon Paasch
- Cole Lesmeister
- Mason Skoglund
- Matthew Josupait
- Sebastian Jung

### Course Information

- **Course:** CSCE 306 - Object-Oriented Software Development
- **Institution:** North Central College
- **Semester:** Fall 2026
- **Project:** Team 1 Final Project
