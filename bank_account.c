/*
 * Bank Account Management System
 * Course: 26GE005 - Problem Solving Using C
 * Demonstrates structures, arrays, functions, pointers, validation and binary files.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ACCOUNTS 100
#define NAME_LEN 50
#define DATA_FILE "accounts.dat"
#define TEMP_FILE "accounts.tmp"
#define MIN_BALANCE 500L
#define MAX_AMOUNT 10000000L
#define FIRST_ACC_NO 1001

struct Account {
    int accNo;
    char name[NAME_LEN];
    long balance;
};

static struct Account accounts[MAX_ACCOUNTS];
static int accountCount = 0;

void readLine(const char *prompt, char *text, size_t size) {
    int ch;
    printf("%s", prompt);
    if (fgets(text, (int)size, stdin) == NULL) {
        printf("\nInput ended. Exiting safely.\n");
        exit(0);
    }
    if (strchr(text, '\n') == NULL) {
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
    text[strcspn(text, "\n")] = '\0';
}

long readLong(const char *prompt, long min, long max) {
    char line[100], extra;
    long value;
    while (1) {
        readLine(prompt, line, sizeof line);
        if (sscanf(line, "%ld %c", &value, &extra) == 1 &&
            value >= min && value <= max) {
            return value;
        }
        printf("Invalid input. Enter a whole number from %ld to %ld.\n", min, max);
    }
}

int isBlank(const char *s) {
    while (*s) {
        if (!isspace((unsigned char)*s)) return 0;
        s++;
    }
    return 1;
}

int findAccount(int accNo) {
    int i;
    for (i = 0; i < accountCount; i++) {
        if (accounts[i].accNo == accNo) return i;
    }
    return -1;
}

void saveAccounts(void) {
    FILE *fp = fopen(TEMP_FILE, "wb");
    if (fp == NULL) {
        printf("Warning: Could not save account records.\n");
        return;
    }
    if (fwrite(&accountCount, sizeof accountCount, 1, fp) != 1 ||
        fwrite(accounts, sizeof(struct Account), (size_t)accountCount, fp) !=
            (size_t)accountCount) {
        printf("Warning: Error while writing account records.\n");
        fclose(fp);
        remove(TEMP_FILE);
        return;
    }
    fclose(fp);
    if (rename(TEMP_FILE, DATA_FILE) != 0) {
        printf("Warning: Could not replace the data file.\n");
        remove(TEMP_FILE);
    }
}

void loadAccounts(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    int savedCount;
    if (fp == NULL) return; /* First run: no saved file yet. */
    if (fread(&savedCount, sizeof savedCount, 1, fp) != 1 ||
        savedCount < 0 || savedCount > MAX_ACCOUNTS) {
        printf("Data file is invalid. Starting with an empty list.\n");
        fclose(fp);
        return;
    }
    if (fread(accounts, sizeof(struct Account), (size_t)savedCount, fp) !=
        (size_t)savedCount) {
        printf("Data file is incomplete. Starting with an empty list.\n");
        memset(accounts, 0, sizeof accounts);
        fclose(fp);
        return;
    }
    accountCount = savedCount;
    fclose(fp);
}

int askAccount(const char *prompt) {
    int accNo = (int)readLong(prompt, 1, 999999);
    int index = findAccount(accNo);
    if (index == -1) printf("Account number not found.\n");
    return index;
}

void createAccount(void) {
    struct Account *a;
    char name[NAME_LEN];
    if (accountCount >= MAX_ACCOUNTS) {
        printf("Account limit reached.\n");
        return;
    }
    do {
        readLine("Enter customer name: ", name, sizeof name);
        if (isBlank(name)) printf("Name cannot be empty.\n");
    } while (isBlank(name));

    a = &accounts[accountCount];
    a->accNo = FIRST_ACC_NO;
    if (accountCount > 0) a->accNo = accounts[accountCount - 1].accNo + 1;
    strncpy(a->name, name, NAME_LEN - 1);
    a->name[NAME_LEN - 1] = '\0';
    a->balance = readLong("Enter opening deposit (minimum Rs.500): ",
                          MIN_BALANCE, MAX_AMOUNT);
    accountCount++;
    saveAccounts();
    printf("Account created successfully. Account number: %d\n", a->accNo);
}

void depositMoney(void) {
    int i = askAccount("Enter account number: ");
    long amount;
    if (i == -1) return;
    amount = readLong("Enter deposit amount: ", 1, MAX_AMOUNT);
    if (accounts[i].balance > MAX_AMOUNT - amount) {
        printf("Transaction rejected: balance limit would be exceeded.\n");
        return;
    }
    accounts[i].balance += amount;
    saveAccounts();
    printf("Deposit successful. New balance: Rs.%ld\n", accounts[i].balance);
}

void withdrawMoney(void) {
    int i = askAccount("Enter account number: ");
    long amount;
    if (i == -1) return;
    amount = readLong("Enter withdrawal amount: ", 1, MAX_AMOUNT);
    if (accounts[i].balance - amount < MIN_BALANCE) {
        printf("Transaction rejected. Minimum balance Rs.%ld must remain.\n",
               MIN_BALANCE);
        return;
    }
    accounts[i].balance -= amount;
    saveAccounts();
    printf("Withdrawal successful. New balance: Rs.%ld\n", accounts[i].balance);
}

void transferMoney(void) {
    int from = askAccount("Enter sender account number: ");
    int to;
    long amount;
    if (from == -1) return;
    to = askAccount("Enter receiver account number: ");
    if (to == -1) return;
    if (from == to) {
        printf("Transfer rejected. Sender and receiver must be different.\n");
        return;
    }
    amount = readLong("Enter transfer amount: ", 1, MAX_AMOUNT);
    if (accounts[from].balance - amount < MIN_BALANCE) {
        printf("Transfer rejected. Minimum balance Rs.%ld must remain.\n",
               MIN_BALANCE);
        return;
    }
    if (accounts[to].balance > MAX_AMOUNT - amount) {
        printf("Transfer rejected. Receiver balance limit would be exceeded.\n");
        return;
    }
    accounts[from].balance -= amount;
    accounts[to].balance += amount;
    saveAccounts();
    printf("Transfer successful.\n");
    printf("Sender balance: Rs.%ld | Receiver balance: Rs.%ld\n",
           accounts[from].balance, accounts[to].balance);
}

void checkBalance(void) {
    int i = askAccount("Enter account number: ");
    if (i == -1) return;
    printf("\nAccount number : %d\nCustomer name  : %s\nBalance        : Rs.%ld\n",
           accounts[i].accNo, accounts[i].name, accounts[i].balance);
}

void displayAll(void) {
    int i;
    if (accountCount == 0) {
        printf("No accounts available.\n");
        return;
    }
    printf("\n%-12s %-25s %s\n", "Account No.", "Customer Name", "Balance");
    printf("------------------------------------------------------\n");
    for (i = 0; i < accountCount; i++) {
        printf("%-12d %-25s Rs.%ld\n", accounts[i].accNo,
               accounts[i].name, accounts[i].balance);
    }
}

void showMenu(void) {
    printf("\n========== BANK ACCOUNT MANAGEMENT SYSTEM ==========\n");
    printf("1. Create account\n");
    printf("2. Deposit money\n");
    printf("3. Withdraw money\n");
    printf("4. Transfer money\n");
    printf("5. Check balance\n");
    printf("6. Display all accounts\n");
    printf("7. Exit\n");
}

int main(void) {
    int choice;
    loadAccounts();
    printf("Loaded %d saved account(s).\n", accountCount);
    do {
        showMenu();
        choice = (int)readLong("Enter your choice (1-7): ", 1, 7);
        switch (choice) {
            case 1: createAccount(); break;
            case 2: depositMoney(); break;
            case 3: withdrawMoney(); break;
            case 4: transferMoney(); break;
            case 5: checkBalance(); break;
            case 6: displayAll(); break;
            case 7: saveAccounts(); printf("Thank you. Data saved. Goodbye!\n"); break;
        }
    } while (choice != 7);
    return 0;
}
