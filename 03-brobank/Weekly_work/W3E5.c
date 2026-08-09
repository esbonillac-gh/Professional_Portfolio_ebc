
#include <stdio.h>
#include "W3E5.h"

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
void printBalance(double balance)
{
    printf("Balance : $%.2f\n", balance);
}

void printMenu(void)// TODO: Print menu options D, W, B, Q.
{
    //edited from W1E2T1
    printf("\n");
    printf("\t\tMenu:\n");
        printf("\t [D] Deposit \n");
        printf("\t [W] Withdraw \n");
        printf("\t [B] Balance\n");              
        printf("\t [Q] Quit\n");  
}

//finished 7/20/26