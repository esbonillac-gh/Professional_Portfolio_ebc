#include <stdio.h>
#include "W4E8.h"
#include "W4E8_Sort.h"

void sortTransactions(double transactions[], int count)
/* TODO: Reuse bubbleSortFloats() to sort the transactions. */
{   
    bubbleSortFloats(transactions, count);
    /*
    //num of passes
    for (int pass = 0; pass < (count - 1); pass++)   
    {
        //compares adjacent values
        //largest val bubbles to end of pass
        for (int j = 0; j < (count - 1 - pass); j++)
        {
            if (transactions[j] > transactions[j + 1])
            {
                double temp = transactions[j];
                transactions[j] = transactions[j + 1];
                transactions[j + 1] = temp;
            }
        }
    }
    */
}

double calculateBalance(const double transactions[], int count)
{
    double sum = 0;
   for(int i = 0; i < count; i++)
    {
        sum += transactions[i];
    }
    return (sum); 
}

void printTransactions(const double transactions[], int count)
    /* TODO: Print each amount with two decimals, one space between values. */
{
    for(int i = 0; i < count; i++)
    {
        if (i>0) {printf(" ");} //spaces before transaction
        printf("%.2f", transactions[i]);
    }
    printf("\n");
}

#ifndef UNIT_TEST
int main(void)
{
    double transactions[] = {200.00, -45.50, 12.75, -10.00, 500.00};
    int count = (int)(sizeof(transactions) / sizeof(transactions[0]));

    sortTransactions(transactions, count);
    printf("Sorted transactions: ");
    printTransactions(transactions, count);
    printf("Balance: %.2f\n", calculateBalance(transactions, count));

    return 0;
}
#endif

/*
gcc -DUNIT_TEST exercise8.c brobank.c tests/test_brobank.c -I. -Itests -o test_brobank -std=c11 -Wall -Wextra -pedantic
./test_brobank
*/