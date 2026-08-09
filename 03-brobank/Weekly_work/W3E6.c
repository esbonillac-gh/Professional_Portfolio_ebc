/*
Name: Esther Bonilla
Date: 7/22/26
Purpose: BroBank with saved balance and transaction history.
Menu:
1 Deposit
2 Withdraw
3 Show Balance
4 Quit
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

//some of this code is coppied from W3E5
double deposit(double balance, double amount);
double withdraw(double balance, double amount);

int isValidAmount(double amount);

// protptype
double loadBalance(void);
void saveBalance(double balance);
void logTransaction(const char type[], double amount, double balance);
void printMenu(void);

int main(void)
{
    double balance = loadBalance(), prev_balance;
    double amount = 0.0;
    char choice = 'B';

    /* TODO:
       Use a do-while loop.
       1 = deposit
       2 = withdraw
       3 = print balance
       4 = save balance and quit

       Log only successful deposits and withdrawals.
    */
    do
    {
    printMenu();
    printf("Choice: ");
    
    if (scanf(" %c", &choice) != 1)
    {
        return 1;
    }
        switch (tolower(choice))
    {
        case 'd':
            printf("Deposit amount: $");
            scanf("%lf", &amount);
            //prevent tracking errors
            prev_balance = balance;
            balance = deposit(balance, amount);
            if(prev_balance != balance)
            {logTransaction("deposit", amount, balance);}
            break;
        case 'w':
            printf("Withdrawal amount: $");
            scanf("%lf", &amount);
            //prevent tracking errors
            prev_balance = balance;
                balance = withdraw(balance, amount);
            if(prev_balance != balance)
            {logTransaction("Withdraw", amount, balance);}
            break;
        case 'b':
            //printf("\n");
            printf("Balance : $%.2f\n", balance);
            break;
        case 'q':
            printf("Current balance: $%.2f\n", balance);
            saveBalance(balance);       
            printf("Quitting...\n");                
            return 0;
        default:

            printf("Invalid choice\n");
        }
    } while (choice != 'q');
   
    return 0;
}

//coppied from W3E5
double deposit(double balance, double amount) // TODO: Add amount to balance and return updated balance. 
{
    (void)amount;    
    if (isValidAmount(amount) != 1)
   {
    balance = balance + amount;
    //printf("Went through\n");
   }
    else 
    {
        printf("Invalid Amount\n");
        return (balance);
    }
    return balance;
}
double withdraw(double balance, double amount) // TODO: Subtract amount from balance only if valid, otherwise return balance. 
{
    (void)amount;
    if (isValidAmount(amount) != 1) //is my amount valid?
   {
    if (balance - amount >= 0)
    {
     balance = balance - amount;   
    }
    else
    {
        printf("Insufficient funds"); // not enough money
    }
   }
 else 
    {
        printf("Invalid Amount\n");
    }    
    return balance;
}
int isValidAmount(double amount)
{
    (void)amount; 
    if (amount > 0) 
    {
       // printf("Valid Amount\n");
        return (0);
    }
   else 
    {
       // printf("Invalid Amount\n");
        return (1); 
    }
}
//new stuff 
double loadBalance(void)    //ideally a 1 line file
{
    /* TODO: Open brobank_data.txt with "r". ; If missing, return 0.0. ; Otherwise read and return the saved balance.*/
    double balance = 0.0;
    FILE *fp = NULL;
    //read mode
    fp = fopen("brobank_data.txt", "r"); 
        //to test local sample_data\\brobank_data.txt    //
    if(fp == NULL) 
    {
        printf("Error: could not open the Data \n");
        printf("Balance: $0.00\n");
        return 0.0;
    }
    else
    {
        //get saved balance   
            //uneeded lined cuz fscanf does it 
            //char line[100]; 
            //fgets(line, sizeof(line), fp); //gets 1st line (1 full line)
        char type[20];
        fscanf(fp, "%20[^,],%lf", type, &balance); 
            //read till comma (caped at 20), then read a double
        fclose(fp);    
    }    
    return balance;
}

void saveBalance(double balance)    //editing said ideally 1 line file
{
    /* TODO: Open brobank_data.txt with "w". ; Write the balance with two decimal places. ; Check fopen() and close the file.*/
    FILE *fp = NULL;
    //write mode
    fp = fopen("brobank_data.txt", "w"); 
        //to test local sample_data\\brobank_data.txt    //
    if(fp == NULL) 
    {
        printf("Error: Could not save balance\n");
        //return 0.0;
    }
    else
    {
        //save balance   
        fprintf(fp, "balance,%.2f",balance);
        fclose(fp);    
    }
    
    //return 0;
}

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
        fprintf(fp, "%s,%.2f,%.2f,%s,\n", 
            type, 
            amount, 
            balance,
            __DATE__); //__DATE__ is a predefined macro
            
        fclose(fp); 
    }
}

void printMenu(void)//done
{
    printf("\n[D] Deposit\n");
    printf("[W] Withdraw\n");
    printf("[B] Show Balance\n");
    printf("[Q] Quit\n");
}

//gcc brobank.c  -Wall -Wextra -std=c11
