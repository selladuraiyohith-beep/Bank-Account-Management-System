#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_ACCOUNTS 100
#define NAME_LEN 50
#define MIN_BALANCE 500
#define MAX_AMOUNT 10000000L
#define FIRST_ACC_NO 1001
struct Account {
    int accNo;
    char name[NAME_LEN];
    long balance;          /* whole rupees */
};
/* Reads one line. Stops the program safely if input ends. */
void readLine(char *text, int size)
{
    int ch;
    if (fgets(text, size, stdin) == NULL) {
        printf("\nInput closed. Exiting.\n");
        exit(0);
    }
    if (strchr(text, '\n') == NULL) {
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
    text[strcspn(text, "\n")] = '\0';
}
/* Keeps asking until a whole number in the range is typed */
long readNumber(const char *prompt, long min, long max)
{
    char line[64], extra;
    long value;
    while (1) {
        printf("%s", prompt);
        readLine(line, sizeof line);
        if (sscanf(line, "%ld %c", &value, &extra) == 1 &&
            value >= min && value <= max) {
            return value;
        }
        printf("Please enter a number from %ld to %ld.\n", min, max);
    }
}
/* Returns the array position of an account, or -1 */
int findAccount(const struct Account list[], int count, int accNo)
{
    int i;
    for (i = 0; i < count; i++) {
        if (list[i].accNo == accNo) {
            return i;
        }
    }
    return -1;
}
/* Asks for an account number; returns NULL if it does not exist */
struct Account *askAccount(struct Account list[], int count, const char *prompt)

{
    int accNo = (int)readNumber(prompt, 1, 999999);
    int i = findAccount(list, count, accNo);
    if (i == -1) {
        printf("Account not found.\n");
        return NULL;
    }
    return &list[i];
}
void createAccount(struct Account list[], int *count)
{
    struct Account *a;
    if (*count == MAX_ACCOUNTS) {
         printf("Bank is full. No more accounts can be added.\n");
         return;
    }
    a = &list[*count];
    do {
         printf("Enter customer name: ");
         readLine(a->name, NAME_LEN);
    } while (strspn(a->name, " ") == strlen(a->name));
    a->balance = readNumber("Enter opening deposit (min 500): ",
                             MIN_BALANCE, MAX_AMOUNT);
    a->accNo = FIRST_ACC_NO + *count;
    (*count)++;
    printf("Account created. Account number: %d\n", a->accNo);
}
void deposit(struct Account list[], int count)
{
    struct Account *a = askAccount(list, count, "Enter account number: ");
    if (a == NULL) {
         return;
    }
    a->balance += readNumber("Enter amount to deposit: ", 1, MAX_AMOUNT);
    printf("Deposit successful. Balance: Rs. %ld\n", a->balance);
}
void withdraw(struct Account list[], int count)
{
    long amount;
    struct Account *a = askAccount(list, count, "Enter account number: ");
    if (a == NULL) {
         return;
    }
    amount = readNumber("Enter amount to withdraw: ", 1, MAX_AMOUNT);
    if (amount > a->balance - MIN_BALANCE) {
         printf("Insufficient balance. Rs. %d must remain.\n", MIN_BALANCE);
         return;
    }
    a->balance -= amount;
    printf("Withdrawal successful. Balance: Rs. %ld\n", a->balance);
}
void transferMoney(struct Account list[], int count)
{
    long amount;
    struct Account *from, *to;
    from = askAccount(list, count, "From account number: ");
    if (from == NULL) {
         return;
    }
    to = askAccount(list, count, "To account number: ");
    if (to == NULL) {
         return;
    }
    if (from == to) {
         printf("Both account numbers are the same.\n");
         return;
    }
    amount = readNumber("Enter amount to transfer: ", 1, MAX_AMOUNT);
    if (amount > from->balance - MIN_BALANCE) {
         printf("Insufficient balance. Rs. %d must remain.\n", MIN_BALANCE);

          return;
      }
      from->balance -= amount;
      to->balance += amount;
      printf("Transfer successful.\n");
}
void showAccount(struct Account list[], int count)
{
    struct Account *a = askAccount(list, count, "Enter account number: ");
    if (a != NULL) {
         printf("Account No : %d\n", a->accNo);
         printf("Name       : %s\n", a->name);
         printf("Balance    : Rs. %ld\n", a->balance);
    }
}
void showAll(const struct Account list[], int count)
{
    int i;
    if (count == 0) {
         printf("No accounts yet.\n");
         return;
    }
    printf("\n%-8s %-20s %s\n", "Acc No", "Name", "Balance (Rs.)");
    for (i = 0; i < count; i++) {
         printf("%-8d %-20s %ld\n", list[i].accNo, list[i].name, list[i].balance);
    }
}
int main(void)
{
    struct Account list[MAX_ACCOUNTS];
    int count = 0;
    int choice;
    do {
         printf("\n===== BANK ACCOUNT MANAGEMENT =====\n");
         printf("1. Create Account\n");
         printf("2. Deposit\n");
         printf("3. Withdraw\n");
         printf("4. Transfer Money\n");
         printf("5. Check Balance\n");
         printf("6. Display All Accounts\n");
         printf("7. Exit\n");
         choice = (int)readNumber("Enter your choice: ", 1, 7);
         switch (choice) {
         case 1: createAccount(list, &count); break;
         case 2: deposit(list, count); break;
         case 3: withdraw(list, count); break;
         case 4: transferMoney(list, count); break;
         case 5: showAccount(list, count); break;
         case 6: showAll(list, count); break;
         case 7: printf("Thank you for banking with us!\n"); break;
         }
    } while (choice != 7);
    return 0;
}
