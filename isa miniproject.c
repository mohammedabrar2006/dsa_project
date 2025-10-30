#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for account node
struct Account {
    int acc_no;
    char name[50];
    float balance;
    struct Account *next;
};

// Head pointer for linked list
struct Account *head = NULL;

// Function prototypes
void createAccount();
void depositMoney();
void withdrawMoney();
void displayAccounts();
struct Account* searchAccount(int acc_no);

int main() {
    int choice;
    while (1) {
        printf("\n******** BANK MANAGEMENT SYSTEM ********\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Display All Accounts\n");
        printf("5. Exit\n");
        printf("----------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                depositMoney();
                break;
            case 3:
                withdrawMoney();
                break;
            case 4:
                displayAccounts();
                break;
            case 5:
                printf("Thank you for using Bank Management System!\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

// Function to create a new account
void createAccount() {
    struct Account *newAcc, *temp;
    newAcc = (struct Account*)malloc(sizeof(struct Account));

    printf("\nEnter Account Number: ");
    scanf("%d", &newAcc->acc_no);
    printf("Enter Account Holder Name: ");
    scanf(" %[^\n]", newAcc->name);
    printf("Enter Initial Deposit: ");
    scanf("%f", &newAcc->balance);
    newAcc->next = NULL;

    // Add new account to end of linked list
    if (head == NULL) {
        head = newAcc;
    } else {
        temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newAcc;
    }
    printf("✅ Account created successfully!\n");
}

// Function to search for an account by account number
struct Account* searchAccount(int acc_no) {
    struct Account *temp = head;
    while (temp != NULL) {
        if (temp->acc_no == acc_no)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

// Function to deposit money
void depositMoney() {
    int acc_no;
    float amount;
    printf("\nEnter Account Number: ");
    scanf("%d", &acc_no);
    struct Account *acc = searchAccount(acc_no);

    if (acc != NULL) {
        printf("Enter amount to deposit: ");
        scanf("%f", &amount);
        if (amount > 0) {
            acc->balance += amount;
            printf("💰 Deposit successful! New Balance: %.2f\n", acc->balance);
        } else {
            printf("Invalid amount!\n");
        }
    } else {
        printf("❌ Account not found!\n");
    }
}

// Function to withdraw money
void withdrawMoney() {
    int acc_no;
    float amount;
    printf("\nEnter Account Number: ");
    scanf("%d", &acc_no);
    struct Account *acc = searchAccount(acc_no);

    if (acc != NULL) {
        printf("Enter amount to withdraw: ");
        scanf("%f", &amount);
        if (amount > 0 && amount <= acc->balance) {
            acc->balance -= amount;
            printf("✅ Withdrawal successful! Remaining Balance: %.2f\n", acc->balance);
        } else {
            printf("❌ Insufficient balance or invalid amount!\n");
        }
    } else {
        printf("❌ Account not found!\n");
    }
}

// Function to display all accounts
void displayAccounts() {
    struct Account *temp = head;
    if (temp == NULL) {
        printf("\nNo accounts to display!\n");
        return;
    }
    printf("\n----------- ACCOUNT DETAILS -----------\n");
    while (temp != NULL) {
        printf("Account No : %d\n", temp->acc_no);
        printf("Name       : %s\n", temp->name);
        printf("Balance    : %.2f\n", temp->balance);
        printf("--------------------------------------\n");
        temp = temp->next;
    }
}
