#include <stdio.h>
#include <stdlib.h>

struct clientData
{
    unsigned int acctNum;
    char lastName[15];
    char firstName[10];
    double balance;
};

unsigned int enterChoice(void);
void textFile(FILE *readPtr);
void updateRecord(FILE *fPtr);
void newRecord(FILE *fPtr);
void deleteRecord(FILE *fPtr);
void depositAmount(FILE *fPtr);
void withdrawAmount(FILE *fPtr);
void transferAmount(FILE *fPtr);
void checkMinimumBalance(FILE *fPtr);

int main(int argc, char *argv[])
{
    FILE *cfPtr;
    unsigned int choice;

    if ((cfPtr = fopen("credit.dat", "rb+")) == NULL)
    {
        printf("%s: File could not be opened.\n", argv[0]);
        exit(-1);
    }

    while ((choice = enterChoice()) != 9)
    {
        switch (choice)
        {
        case 1:
            textFile(cfPtr);
            break;
        case 2:
            updateRecord(cfPtr);
            break;
        case 3:
            newRecord(cfPtr);
            break;
        case 4:
            deleteRecord(cfPtr);
            break;
        case 5:
            depositAmount(cfPtr);
            break;
        case 6:
            withdrawAmount(cfPtr);
            break;
        case 7:
            transferAmount(cfPtr);
            break;
        case 8:
            checkMinimumBalance(cfPtr);
            break;
        default:
            puts("Incorrect choice");
            break;
        }
    }

    fclose(cfPtr);
    return 0;
}

void depositAmount(FILE *fPtr)
{
    unsigned int account;
    double amount;
    struct clientData client = {0, "", "", 0.0};

    printf("Enter account number for deposit: ");
    scanf("%u", &account);

    fseek(fPtr, (account - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account not found.\n");
        return;
    }

    printf("Enter deposit amount: ");
    scanf("%lf", &amount);

    client.balance += amount;

    fseek(fPtr, -sizeof(struct clientData), SEEK_CUR);
    fwrite(&client, sizeof(struct clientData), 1, fPtr);

    printf("Deposit successful. New Balance = %.2f\n", client.balance);
}

void withdrawAmount(FILE *fPtr)
{
    unsigned int account;
    double amount;
    struct clientData client = {0, "", "", 0.0};

    printf("Enter account number for withdraw: ");
    scanf("%u", &account);

    fseek(fPtr, (account - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account not found.\n");
        return;
    }

    printf("Enter withdraw amount: ");
    scanf("%lf", &amount);

    if (amount > client.balance)
    {
        printf("Insufficient balance.\n");
        return;
    }

    client.balance -= amount;

    fseek(fPtr, -sizeof(struct clientData), SEEK_CUR);
    fwrite(&client, sizeof(struct clientData), 1, fPtr);

    printf("Withdraw successful. New Balance = %.2f\n", client.balance);
}

void transferAmount(FILE *fPtr)
{
    unsigned int fromAcc, toAcc;
    double amount;
    struct clientData sender = {0, "", "", 0.0};
    struct clientData receiver = {0, "", "", 0.0};

    printf("Enter sender account number: ");
    scanf("%u", &fromAcc);
    printf("Enter receiver account number: ");
    scanf("%u", &toAcc);
    printf("Enter transfer amount: ");
    scanf("%lf", &amount);

    fseek(fPtr, (fromAcc - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&sender, sizeof(struct clientData), 1, fPtr);

    fseek(fPtr, (toAcc - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&receiver, sizeof(struct clientData), 1, fPtr);

    if (sender.acctNum == 0 || receiver.acctNum == 0)
    {
        printf("One of the accounts does not exist.\n");
        return;
    }

    if (amount > sender.balance)
    {
        printf("Insufficient balance for transfer.\n");
        return;
    }

    sender.balance -= amount;
    receiver.balance += amount;

    fseek(fPtr, (fromAcc - 1) * sizeof(struct clientData), SEEK_SET);
    fwrite(&sender, sizeof(struct clientData), 1, fPtr);

    fseek(fPtr, (toAcc - 1) * sizeof(struct clientData), SEEK_SET);
    fwrite(&receiver, sizeof(struct clientData), 1, fPtr);

    printf("Transfer successful.\n");
}

void checkMinimumBalance(FILE *fPtr)
{
    unsigned int account;
    struct clientData client = {0, "", "", 0.0};

    printf("Enter account number to check balance: ");
    scanf("%u", &account);

    fseek(fPtr, (account - 1) * sizeof(struct clientData), SEEK_SET);
    fread(&client, sizeof(struct clientData), 1, fPtr);

    if (client.acctNum == 0)
    {
        printf("Account not found.\n");
        return;
    }

    if (client.balance < 1000)
        printf("Warning: Minimum balance is below 1000. Current Balance = %.2f\n", client.balance);
    else
        printf("Minimum balance maintained. Current Balance = %.2f\n", client.balance);
}

unsigned int enterChoice(void)
{
    unsigned int menuChoice;

    printf("\nEnter your choice\n"
           "1 - Create accounts.txt\n"
           "2 - Update account\n"
           "3 - Add new account\n"
           "4 - Delete account\n"
           "5 - Deposit amount\n"
           "6 - Withdraw amount\n"
           "7 - Transfer amount\n"
           "8 - Check minimum balance\n"
           "9 - End program\n? ");

    scanf("%u", &menuChoice);
    return menuChoice;
}