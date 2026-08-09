/*
    Boss Level - BroBank Compound Growth (10 Points)
    File: brobank.c 
    Problem: Add a compound-growth feature to BroBank.  
    Requirements:
        - Add a menu option for compound growth.
        - Ask for starting balance, rate, and number of years.
        - Use a loop to update balance each year.
        - Print a year-by-year table. 
    Test Cases:
        1. 1000, 5%, 2 years  -> Year 1: 1050.00; Year 2: 1102.50
        2. 500, 0%, 3 years   -> Balance stays 500.00 each year.
        3. Negative years     -> Print invalid input message. 
    Common Trap: using 5 instead of 0.05 for a 5% rate. 
    Everything happens right in main() - no separate functions. If you
    already have a BroBank program from a previous exercise, add this
    menu option into that file's main() instead of using this one.
 */

#include <stdio.h>

int main(void) {

    int choice;
    double balance, rate;
    int yr;

    //do while, runs smth once, if condition is T, keeps running
    do {
        printf("=== BroBank ===\n");
        printf("1. Compound Growth\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf(" %d", &choice);
            getchar();
            printf("\n");

        if (choice == 1) {
            /* TODO: ask for starting balance, rate (as a percent), and number of years */
            /* TODO: if years is negative, print an invalid-input message
            ; otherwise use a loop to update the balance each year and print "Year N: balance" */            
            printf("What's the starting balance? ");
                scanf(" %lf", &balance);
                printf("\n");
                if (balance < 0){   //no neg balance
                    printf("Invalid balance.\n");
                    continue;
                    }
            printf("What's the rate? ");
                scanf(" %lf", &rate);
                printf("\n"); 
                if (rate < 0){   //no neg rate
                    printf("Invalid rate.\n");
                    continue;
                    }
            printf("After how many years? ");
                scanf(" %u", &yr); //unsigned
                printf("\n"); 
                if (yr < 0){   //no neg years
                    printf("Invalid number of years.\n");
                    continue;
                    }

            //now calculate the rate
            rate = rate/100; //get rid percentage
            printf("\n\tNew Balance\n");
            for(int i = 1; i <= yr ; i++){    //calc for each year
                //recalculate balance with yearly compound intrest
                balance*=(1 + rate); //self sustaining rate
                printf("Year %d \t%.2lf\n",i,balance);
                }
            printf("\n");
            } 
        else if (choice != 0) { //if we are not 0
            printf("Invalid option.\n\n");
            continue;
            }
    } 
    while (choice != 0);

    return 0; //auto hits here at 0
}
