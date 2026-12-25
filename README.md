# Bank Account Management System

A menu-driven console mini project written in C for **26GE005 – Problem Solving Using C**. It demonstrates structures, arrays, functions, pointers, strings, loops, conditions and a switch statement.

## Features
1. Create a bank account
2. Deposit money
3. Withdraw money
4. Transfer money between accounts
5. Check an account balance
6. Display all accounts
7. Exit

## Banking rules and limits
- Supports up to 100 accounts.
- Account numbers are assigned automatically, starting at 1001.
- Opening deposit must be at least Rs. 500.
- A minimum balance of Rs. 500 must remain after a withdrawal or transfer.
- Transactions accept whole rupees, from Rs. 1 to Rs. 1,00,00,000.
- Money cannot be transferred to the same account.
- Account records are held in memory and are cleared when the program exits.
- This is an educational demonstration, not a real banking application. It has no password/PIN security or persistent database.

## Requirements
- GCC compiler (or another C99-compatible compiler)
- Windows, Linux or macOS

## Compile and run

Linux / macOS:
```bash
gcc -std=c99 -Wall -Wextra -pedantic bank_account.c -o bank
./bank
```

Windows (MinGW):
```bash
gcc -std=c99 -Wall -Wextra -pedantic bank_account.c -o bank.exe
bank.exe
```

Or use the included Makefile:
```bash
make
./bank
```

## Project files
- `bank_account.c` – complete C source code.
- `Makefile` – GCC build shortcut.
- `Bank_Account_Management_System_ECE_Updated.pdf` – original mini project report.

## Team
**Bannari Amman Institute of Technology, Sathyamangalam**  
Department of Electrical and Communication Engineering  
Academic year 2026–27 | Semester I

| Student | Register number | Contribution |
|---|---|---|
| Yohith S | 7376261EC470 | Account structure, account creation and main menu |
| Rohith M | 7376261EC368 | Deposit, withdrawal and transfer functions |
| Sandeep G | 7376261EC381 | Input validation, testing and project report |

**Course faculty:** Swathy priyadharsini P

## Testing
The project report records tests for account creation, low opening deposit, deposit, withdrawal, minimum-balance protection, transfer, invalid account number and invalid menu input.

## License
Provided for academic learning and demonstration.
