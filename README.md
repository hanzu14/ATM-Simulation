# Smart ATM System

A console-based ATM simulation written in C++. This is a learning project that demonstrates basic programming concepts through simple banking-style operations.

## Features

- Create a new account
- Log in with an account number and PIN
- Check account balance
- Deposit money
- Withdraw money
- Transfer money between accounts
- Delete an account
- Save and load account records using a local text file

## Concepts Used

- C++ structures
- Arrays
- Functions
- Loops and `switch` statements
- Conditional statements
- File handling with `ifstream` and `ofstream`
- Basic input validation

## Requirements

- A C++ compiler such as GCC or MinGW

## Build and Run

### Windows (MinGW)

```bash
g++ ATM.cpp -o ATM.exe
ATM.exe
```

### Linux / macOS

```bash
g++ ATM.cpp -o atm
./atm
```

## Data File

The program reads and writes account records in a local file named `Accounts.txt`. The file is created or updated when the program saves account information.

**Important:** This is an educational simulation, not a real banking application. It does not provide production-grade authentication or secure storage. Do not use real account details, real PINs, or personal financial information with this program.

## Project Status

Educational C++ project. Features and code may be improved as I continue learning software development.

## Local Data and Git

`Accounts.txt` is generated or updated locally by the program and is excluded through `.gitignore`. Keep it on your own computer; do not commit real or sample account records to the public repository.
