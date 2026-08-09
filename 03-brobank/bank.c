//bank.c
#include "bank.h"

#include <stdio.h>
#include <string.h>
#include <ctype.h>

//W3E5
void printBalance(double balance)
{
    printf("Balance : $%.2f\n", balance);
}
    //edited 8/8/2026
void printMenu(void)// TODO: Print menu options D, W, B, Q.
{
    //edited from W1E2T1
    printf("\n");
    printf("\t\tMenu:\n");
        printf("\t [D] Deposit \n");
        printf("\t [W] Withdraw \n");
        printf("\t [B] Balance\n"); 
        printf("\t [T] View Transactions\n");              
        printf("\t [Q] Quit\n");  
}

//W3E6
    //type from *bank_action_names[]
void logTransaction(const char type[], double amount, double balance)
{
    /* TODO:
        Open transactions.txt with "a", not "w".
        Append type, amount, and resulting balance.
        Check fopen() and close the file.
    */
    FILE *fp = NULL;
    //append mode
    fp = fopen("transactions.txt", "a"); 
        //to test local sample_data\\brobank_data.txt    //
    if(fp == NULL) 
    {
        printf("Error: could not open the transaction file \n");
        //return 0;
    }
    else
    {
        //choise doesn't exist in here
        fprintf(fp, "%s,%.2f,%.2f, %s,\n", 
            type, 
            amount, 
            balance,
            __DATE__); //__DATE__ is a predefined macro
            
        fclose(fp); 
    }
}

//W4E8
    //completly rewritten to handle files 8/8/2026
void printTransactions(void)
    /* TODO: Print each amount with two decimals, one space between values. */
{
    FILE *fp = NULL;
    fp = fopen("transactions.txt", "r");

    if(fp == NULL) //test if opened
    {
        printf("Error: could not open notes.txt\n");
        return;
    }

//print every line
    char line[256]; //text buffer to not need to keep recollecting
    printf("|%15s|%10s|%10s|%10s|\n", "Date:", "Type:", "Balance: ", "Amount: ");
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        //printf("%s", line); //print string
    //lets analyze the string first
        //"%s,%.2f,%.2f, %s,\n" type, amount, balance,__DATE__
        char type[21], date[21]; double amount,balance; 

        //read 20 chars till, (not just any string)
            //valid c but showing red
        sscanf(line,"%19[^,],%lf,%lf,%19[^,],", 
            type, &amount, &balance, date);

        //trying to align it
            //max 10 digits including .2
        printf("|%15s|%10s|% 10.2lf|% 10.2lf|\n",
                date, type, balance, amount);

    }

    fclose(fp); //release the file
}

//written by me
void resetTransactions(void)
{
    FILE *fp = NULL;
    //write mode
    fp = fopen("transactions.txt", "w"); 
        //to test local sample_data\\brobank_data.txt    //
    if(fp == NULL) 
    {
        printf("Error: could not open the transaction file \n");
        //return 0;
    }
    else
    {
        fclose(fp); 
    }
}