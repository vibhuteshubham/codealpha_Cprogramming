
#include <stdio.h>

struct Account {
    int accountNumber;
    char name[50];
    float balance;
};

void createAccount() {
    struct Account a;

    printf("Enter Account Number: ");
    scanf("%d", &a.accountNumber);

    printf("Enter Account Holder Name: ");
    scanf(" %49[^\n]", a.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &a.balance);

    if (a.balance < 0) {
        printf("Balance cannot be negative!\n");
        return;
    }

    FILE *fp = fopen("account.dat", "wb");

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    fwrite(&a, sizeof(a), 1, fp);
    fclose(fp);

    printf("Account created successfully!\n");
}

void deposit() {
    struct Account a;
    float amount;

    FILE *fp = fopen("account.dat", "rb+");

    if (fp == NULL) {
        printf("Create account first!\n");
        return;
    }

    if (fread(&a, sizeof(a), 1, fp) != 1) {
        printf("Unable to read account!\n");
        fclose(fp);
        return;
    }

    printf("Enter deposit amount: ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("Enter a valid amount!\n");
    } else {
        a.balance += amount;
        rewind(fp);
        fwrite(&a, sizeof(a), 1, fp);
        printf("Deposit successful!\n");
        printf("Current Balance: %.2f\n", a.balance);
    }

    fclose(fp);
}

void withdraw() {
    struct Account a;
    float amount;

    FILE *fp = fopen("account.dat", "rb+");

    if (fp == NULL) {
        printf("Create account first!\n");
        return;
    }

    if (fread(&a, sizeof(a), 1, fp) != 1) {
        printf("Unable to read account!\n");
        fclose(fp);
        return;
    }

    printf("Enter withdrawal amount: ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("Invalid amount!\n");
    } else if (amount > a.balance) {
        printf("Insufficient balance!\n");
    } else {
        a.balance -= amount;
        rewind(fp);
        fwrite(&a, sizeof(a), 1, fp);
        printf("Withdrawal successful!\n");
        printf("Remaining Balance: %.2f\n", a.balance);
    }

    fclose(fp);
}

void balanceEnquiry() {
    struct Account a;

    FILE *fp = fopen("account.dat", "rb");

    if (fp == NULL) {
        printf("Create account first!\n");
        return;
    }

    if (fread(&a, sizeof(a), 1, fp) == 1) {
        printf("\n--- ACCOUNT DETAILS ---\n");
        printf("Account Number: %d\n", a.accountNumber);
        printf("Account Holder: %s\n", a.name);
        printf("Balance: %.2f\n", a.balance);
    } else {
        printf("Unable to read account!\n");
    }

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\n===== BANKING SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Balance Enquiry\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: balanceEnquiry(); break;
            case 5: printf("Thank you for using our system!\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 5);

    return 0;
}
