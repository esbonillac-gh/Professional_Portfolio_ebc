#include <stdio.h>
#include "W4E7.h"

//def
void deposit(double *balance, double amount)
    /* TODO:
     * - Return safely if balance is NULL or amount <= 0.
     * - Otherwise update the caller's balance through the pointer.
     */
{
    //if nowhere to store or neg numbers
    if((balance == NULL) || (amount <= 0))
    {return;}
    *balance += amount;
}

int withdraw(double *balance, double amount)
    /* TODO:
     * - Return 0 for NULL balance, invalid amount, or overdraft.
     * - For a valid withdrawal, update *balance and return 1.
     */
{
    //if nowhere to store or neg numbers
    if((balance == NULL) || (amount <= 0) || (0 > *balance - amount))
    {return(0);} 
    *balance -= amount;
    return(1);
}

#ifndef BROBANK_NO_MAIN
int main(void)
{
    double balance = 1000.00;
    int choice;

    do
    {
        printf("\n=== BroBank v0.7 ===\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Show Balance\n");
        printf("0. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input.\n");
            return 1;
        }

        if (choice == 1)
        {
            double amount;
            printf("Deposit amount: ");
            scanf("%lf", &amount);
            deposit(&balance, amount);
            printf("Balance: $%.2f\n", balance);
        }
        else if (choice == 2)
        {
            double amount;
            printf("Withdrawal amount: ");
            scanf("%lf", &amount);
            if (withdraw(&balance, amount))
                printf("Balance: $%.2f\n", balance);
            else
                printf("Withdrawal rejected. Balance: $%.2f\n", balance);
        }
        else if (choice == 3)
        {
            printf("Balance: $%.2f\n", balance);
        }
    } while (choice != 0);

    return 0;
}
#endif

/*
gcc -std=c11 -Wall -Wextra -pedantic brobank.c -o brobank
./brobank
*/