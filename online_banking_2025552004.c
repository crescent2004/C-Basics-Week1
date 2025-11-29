
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FILE_NAME "accounts.dat"

typedef struct {
    char description[120];
} Transaction;

typedef struct {
    char fullName[50];
    char accountNumber[20];
    char password[20];
    double balance;
    int tCount;                // number of transactions
    Transaction history[100];  // transaction list
} Account;

Account accounts[100];
int accountCount = 0;

/* ============================
     Save ALL accounts to file
   ============================ */
void saveAccounts() {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (!fp) {
        printf("Error saving accounts!\n");
        return;
    }
    fwrite(accounts, sizeof(Account), accountCount, fp);
    fclose(fp);
}

/* ============================
     Load accounts from file
   ============================ */
void loadAccounts() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) return; // file doesn't exist yet
    accountCount = fread(accounts, sizeof(Account), 100, fp);
    fclose(fp);
}

/* ============================
   Get timestamp string
   ============================ */
void getTimestamp(char *buffer) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    sprintf(buffer, "%02d-%02d-%d %02d:%02d",
            t->tm_mday, t->tm_mon + 1, t->tm_year + 1900,
            t->tm_hour, t->tm_min);
}

/* ============================
     Register an account
   ============================ */
void registerAccount() {
    Account acc;

    printf("Enter Full Name: ");
    scanf(" %[^\n]", acc.fullName);

    printf("Enter Account Number: ");
    scanf("%s", acc.accountNumber);

    printf("Create Password: ");
    scanf("%s", acc.password);

    printf("Initial Deposit: ");
    scanf("%lf", &acc.balance);

    acc.tCount = 0;

    char timeStr[40];
    getTimestamp(timeStr);
    sprintf(acc.history[acc.tCount++].description,
            "Account created (%s) | Initial Deposit: %.2f",
            timeStr, acc.balance);

    accounts[accountCount++] = acc;
    saveAccounts();

    printf("Account Registered Successfully!\n");
}

/* ============================
     Find account by number
   ============================ */
int findAccount(char accNum[]) {
    for (int i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].accountNumber, accNum) == 0)
            return i;
    }
    return -1;
}

/* ============================
     Deposit
   ============================ */
void depositMoney(int index) {
    double amount;
    printf("Enter deposit amount: ");
    scanf("%lf", &amount);

    accounts[index].balance += amount;

    char timeStr[40];
    getTimestamp(timeStr);

    sprintf(accounts[index].history[accounts[index].tCount++].description,
            "Deposit %.2f (%s)", amount, timeStr);

    saveAccounts();
    printf("Deposit successful! New Balance: %.2f\n",
           accounts[index].balance);
}

/* ============================
     Withdraw
   ============================ */
void withdrawMoney(int index) {
    double amount;
    printf("Enter withdrawal amount: ");
    scanf("%lf", &amount);

    if (amount > accounts[index].balance) {
        printf("Insufficient balance!\n");
        return;
    }

    accounts[index].balance -= amount;

    char timeStr[40];
    getTimestamp(timeStr);

    sprintf(accounts[index].history[accounts[index].tCount++].description,
            "Withdraw %.2f (%s)", amount, timeStr);

    saveAccounts();
    printf("Withdrawal successful! New Balance: %.2f\n",
           accounts[index].balance);
}

/* ============================
     Transfer
   ============================ */
void transferMoney(int index) {
    char targetAcc[20];
    printf("Enter recipient account number: ");
    scanf("%s", targetAcc);

    int target = findAccount(targetAcc);
    if (target == -1) {
        printf("Recipient not found!\n");
        return;
    }

    double amount;
    printf("Enter amount to transfer: ");
    scanf("%lf", &amount);

    if (amount > accounts[index].balance) {
        printf("Insufficient balance!\n");
        return;
    }

    accounts[index].balance -= amount;
    accounts[target].balance += amount;

    char timeStr[40];
    getTimestamp(timeStr);

    sprintf(accounts[index].history[accounts[index].tCount++].description,
            "Sent %.2f to %s (%s)", amount,
            accounts[target].accountNumber, timeStr);

    sprintf(accounts[target].history[accounts[target].tCount++].description,
            "Received %.2f from %s (%s)", amount,
            accounts[index].accountNumber, timeStr);

    saveAccounts();
    printf("Transfer Successful!\n");
}

/* ============================
     Show Transaction History
   ============================ */
void showHistory(int index) {
    printf("\n===== Transaction History =====\n");
    for (int i = 0; i < accounts[index].tCount; i++) {
        printf("%d. %s\n", i + 1, accounts[index].history[i].description);
    }
}

/* ============================
     Login system
   ============================ */
void loginAccount() {
    char accNum[20], pass[20];

    printf("Enter Account Number: ");
    scanf("%s", accNum);

    int index = findAccount(accNum);
    if (index == -1) {
        printf("Account not found!\n");
        return;
    }

    printf("Enter Password: ");
    scanf("%s", pass);

    if (strcmp(pass, accounts[index].password) != 0) {
        printf("Incorrect password!\n");
        return;
    }

    int option;
    do {
        printf("\n===== ACCOUNT MENU =====\n");
        printf("Welcome %s\n", accounts[index].fullName);
        printf("Balance: %.2f\n", accounts[index].balance);
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Transfer\n");
        printf("4. Transaction History\n");
        printf("0. Logout\n");
        printf("Enter option: ");
        scanf("%d", &option);

        switch (option) {
            case 1: depositMoney(index); break;
            case 2: withdrawMoney(index); break;
            case 3: transferMoney(index); break;
            case 4: showHistory(index); break;
            case 0: printf("Logged out.\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (option != 0);
}

/* ============================
     MAIN MENU
   ============================ */
int main() {
    loadAccounts();

    int choice;

    while (1) {
        printf("\n===== ONLINE BANKING SYSTEM =====\n");
        printf("1. Register Account\n");
        printf("2. Login\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: registerAccount(); break;
            case 2: loginAccount(); break;
            case 0:
                saveAccounts();
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}
 return;
}
