// Bank-account program reads a random-access file sequentially,
// updates data already written to the file, creates new data to
// be placed in the file, deletes data previously in the file,
// and provides additional features like listing and searching accounts.

#include <stdio.h>
#include <stdlib.h>

// clientData structure definition
struct clientData
{
    unsigned int acctNum; // account number
    char lastName[15];    // account last name
    char firstName[10];   // account first name
    double balance;       // account balance
}; // end structure clientData

// constants
#define MAX_RECORDS 100
#define RECORD_SIZE sizeof(struct clientData)

// blank record
static const struct clientData blankClient = {0, "", "", 0.0};

// prototypes
unsigned int enterChoice(void);
void listAllAccounts(FILE *readPtr);
void textFile(FILE *readPtr);
void updateRecord(FILE *fPtr);
void newRecord(FILE *fPtr);
void deleteRecord(FILE *fPtr);
void searchRecord(FILE *fPtr); // new feature
void clearInputBuffer(void);

int main(int argc, char *argv[])
{
    FILE *cfPtr;         // credit.dat file pointer
    unsigned int choice; // user's choice

    // fopen opens the file; if file does not exist, create and initialize it
    if ((cfPtr = fopen("credit.dat", "rb+")) == NULL)
    {
        FILE *newPtr;

        if ((newPtr = fopen("credit.dat", "wb+")) == NULL)
        {
            printf("%s: File could not be opened.\n", argv[0]);
            exit(1);
        }

        // initialize file with empty records
        for (int i = 0; i < MAX_RECORDS; i++)
        {
            fwrite(&blankClient, RECORD_SIZE, 1, newPtr);
        }

        fclose(newPtr);

        // reopen file in read/write mode
        cfPtr = fopen("credit.dat", "rb+");
    }

    // enable user to specify action
    while ((choice = enterChoice()) != 7)
    {
        switch (choice)
        {
        // list all accounts
        case 1:
            listAllAccounts(cfPtr);
            break;

        // create text file from record file
        case 2:
            textFile(cfPtr);
            break;

        // update record
        case 3:
            updateRecord(cfPtr);
            break;

        // create record
        case 4:
            newRecord(cfPtr);
            break;

        // delete existing record
        case 5:
            deleteRecord(cfPtr);
            break;

        // search account (new feature)
        case 6:
            searchRecord(cfPtr);
            break;

        default:
            puts("Incorrect choice");
            break;
        } // end switch
    }     // end while

    fclose(cfPtr); // fclose closes the file
    return 0;
} // end main

// clear input buffer
void clearInputBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// create formatted text file for printing
void textFile(FILE *readPtr)
{
    FILE *writePtr; // accounts.txt file pointer
    struct clientData client = {0, "", "", 0.0};

    if ((writePtr = fopen("accounts.txt", "w")) == NULL)
    {
        puts("File could not be opened.");
    }
    else
    {
        rewind(readPtr);

        fprintf(writePtr, "%-6s%-16s%-11s%10s\n",
                "Acct", "Last Name", "First Name", "Balance");

        while (fread(&client, RECORD_SIZE, 1, readPtr) == 1)
        {
            if (client.acctNum != 0)
            {
                fprintf(writePtr, "%-6u%-16s%-11s%10.2f\n",
                        client.acctNum,
                        client.lastName,
                        client.firstName,
                        client.balance);
            }
        }

        fclose(writePtr);
    }
} // end function textFile

// list all accounts
void listAllAccounts(FILE *readPtr)
{
    struct clientData client = {0, "", "", 0.0};

    rewind(readPtr);

    printf("%-6s%-16s%-11s%10s\n",
           "Acct", "Last Name", "First Name", "Balance");

    while (fread(&client, RECORD_SIZE, 1, readPtr) == 1)
    {
        if (client.acctNum != 0)
        {
            printf("%-6u%-16s%-11s%10.2f\n",
                   client.acctNum,
                   client.lastName,
                   client.firstName,
                   client.balance);
        }
    }
} // end function listAllAccounts

// update balance in record
void updateRecord(FILE *fPtr)
{
    unsigned int account;
    double transaction;
    struct clientData client = {0, "", "", 0.0};

    printf("Enter account to update (1 - 100): ");
    scanf("%u", &account);
    clearInputBuffer();

    if (account < 1 || account > MAX_RECORDS)
    {
        printf("Invalid account number.\n");
        return;
    }

    fseek(fPtr, (account - 1) * RECORD_SIZE, SEEK_SET);

    if (fread(&client, RECORD_SIZE, 1, fPtr) != 1 || client.acctNum == 0)
    {
        printf("Account #%u has no information.\n", account);
    }
    else
    {
        printf("%-6u%-16s%-11s%10.2f\n",
               client.acctNum, client.lastName,
               client.firstName, client.balance);

        printf("Enter charge (+) or payment (-): ");
        scanf("%lf", &transaction);
        clearInputBuffer();

        client.balance += transaction;

        fseek(fPtr, -(long)RECORD_SIZE, SEEK_CUR);
        fwrite(&client, RECORD_SIZE, 1, fPtr);

        printf("Updated Balance: %.2f\n", client.balance);
    }
} // end function updateRecord

// delete an existing record
void deleteRecord(FILE *fPtr)
{
    unsigned int accountNum;
    struct clientData client;

    printf("Enter account number to delete (1 - 100): ");
    scanf("%u", &accountNum);
    clearInputBuffer();

    if (accountNum < 1 || accountNum > MAX_RECORDS)
    {
        printf("Invalid account number.\n");
        return;
    }

    fseek(fPtr, (accountNum - 1) * RECORD_SIZE, SEEK_SET);

    if (fread(&client, RECORD_SIZE, 1, fPtr) != 1 || client.acctNum == 0)
    {
        printf("Account %u does not exist.\n", accountNum);
    }
    else
    {
        fseek(fPtr, -(long)RECORD_SIZE, SEEK_CUR);
        fwrite(&blankClient, RECORD_SIZE, 1, fPtr);

        printf("Account %u deleted.\n", accountNum);
    }
} // end function deleteRecord

// create and insert record
void newRecord(FILE *fPtr)
{
    struct clientData client = {0, "", "", 0.0};
    unsigned int accountNum;

    printf("Enter new account number (1 - 100): ");
    scanf("%u", &accountNum);
    clearInputBuffer();

    if (accountNum < 1 || accountNum > MAX_RECORDS)
    {
        printf("Invalid account number.\n");
        return;
    }

    fseek(fPtr, (accountNum - 1) * RECORD_SIZE, SEEK_SET);

    fread(&client, RECORD_SIZE, 1, fPtr);

    if (client.acctNum != 0)
    {
        printf("Account #%u already contains information.\n", accountNum);
    }
    else
    {
        printf("Enter lastname firstname balance:\n");
        scanf("%14s %9s %lf",
              client.lastName,
              client.firstName,
              &client.balance);
        clearInputBuffer();

        client.acctNum = accountNum;

        fseek(fPtr, (accountNum - 1) * RECORD_SIZE, SEEK_SET);
        fwrite(&client, RECORD_SIZE, 1, fPtr);

        printf("Account created successfully.\n");
    }
} // end function newRecord

// search account (new functionality)
void searchRecord(FILE *fPtr)
{
    unsigned int accountNum;
    struct clientData client;

    printf("Enter account number to search: ");
    scanf("%u", &accountNum);
    clearInputBuffer();

    if (accountNum < 1 || accountNum > MAX_RECORDS)
    {
        printf("Invalid account number.\n");
        return;
    }

    fseek(fPtr, (accountNum - 1) * RECORD_SIZE, SEEK_SET);

    if (fread(&client, RECORD_SIZE, 1, fPtr) != 1 || client.acctNum == 0)
    {
        printf("Account not found.\n");
    }
    else
    {
        printf("Account Found:\n");
        printf("Name: %s %s\n", client.firstName, client.lastName);
        printf("Balance: %.2f\n", client.balance);
    }
} // end function searchRecord

// enable user to input menu choice
unsigned int enterChoice(void)
{
    unsigned int menuChoice;

    printf("\nEnter your choice\n"
           "1 - list all accounts\n"
           "2 - store a formatted text file (accounts.txt)\n"
           "3 - update an account\n"
           "4 - add a new account\n"
           "5 - delete an account\n"
           "6 - search an account\n"
           "7 - end program\n? ");

    scanf("%u", &menuChoice);
    clearInputBuffer();

    return menuChoice;
} // end function enterChoice