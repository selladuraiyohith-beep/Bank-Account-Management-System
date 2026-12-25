# Bank Account Management System using Structures and Files

**Course:** 26GE005 – Problem Solving Using C  
**Institution:** Bannari Amman Institute of Technology, Sathyamangalam  
**Department:** Electrical and Communication Engineering  
**Faculty:** Swathy priyadharsini P

## Project team
| Student | Register number |
|---|---|
| Yohith S | 7376261EC470 |
| Rohith M | 7376261EC368 |
| Sandeep G | 7376261EC381 |

## Overview
A menu-driven C program to create bank accounts, deposit, withdraw, transfer money, check balances and display all accounts. It uses a structure, an array of structures, modular functions, input validation and binary file handling.

## Features
- Create up to 100 accounts with automatically generated account numbers.
- Deposit, withdraw and transfer whole-rupee amounts.
- Check one account or display all accounts.
- Validate menu choices, account numbers, names and transaction amounts.
- Maintain a minimum balance of Rs.500 after withdrawals and transfers.
- Save records in `accounts.dat` and reload them at the next run.

## Requirements
- GCC C compiler supporting C99
- Windows, Linux or macOS terminal
- Make (optional)

## Compile and run
```bash
gcc -std=c99 -Wall -Wextra -pedantic bank_account.c -o bank
./bank
```
On Windows:
```bash
gcc -std=c99 -Wall -Wextra -pedantic bank_account.c -o bank.exe
bank.exe
```
Or run `make` and then `./bank`.

## Files
- `bank_account.c` – complete commented source code
- `Makefile` – build instructions
- `accounts.dat` – created automatically when the program saves account records
- `screenshots/` – sample program output images
- `docs/` – project report PDF

## Banking rules and limitations
- Opening deposit and minimum maintained balance: Rs.500.
- Maximum transaction amount: Rs.1,00,00,000.
- Records are stored locally in a binary file; this is an academic demonstration, not a real banking application.
- No authentication, encryption, database, audit log or multi-user protection is implemented. Do not use real customer or financial data.

## Syllabus concepts demonstrated
Structures, arrays, functions, pointers, strings, loops, decision making, switch statement, input validation, and binary file operations (`fopen`, `fread`, `fwrite`, `fclose`).

## Test summary
Tested compilation with GCC C99 and checked account creation, persistence, deposit, withdrawal, transfer, invalid account, and minimum-balance rejection. See the report for test cases.

## Team contribution
- **Yohith S:** account structure, account creation and main menu.
- **Rohith M:** deposit, withdrawal and transfer operations.
- **Sandeep G:** input validation, file handling, testing and report preparation.
