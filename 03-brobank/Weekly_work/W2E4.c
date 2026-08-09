/*
Boss Level - BroBank Table Report (10 Points)
File: brobank.c
Goal: Add a transaction table to your BroBank project.
What to Do:
    - Store transaction data in arrays.
    - Print a table of transactions.
    - Show the running balance.
Sample Test Cases:
    1. No transactions          -> "No transactions this session."
    2. Deposit 100, Withdraw 30 -> Running balance: 100 -> 70
Common Bug: forgetting to update the running balance before printing
the next row.
Everything happens right in main() - no separate functions. If you
already have a BroBank program from a previous exercise, add this
table report into that file's main() instead of using this one.
Challenge (+Bonus): add one extra feature or one extra test case.
 */

#include <stdio.h>

int main(void) {
    int select = 0; 
    double deposit_amount = 0, withdraw_amount = 0;
    //balance is running not stored
    double balance = 0 ; //initialize so no randoms
    //transactions
    char T_types[20]; 
    double T_Amounts[20] = {0}; 
    int T_Count = 0;
    do{
        
        //copied from W1E2T1
        printf("\n");
        printf("\t\tMenu:\n");
            printf("\t [1] Deposit \n");
            printf("\t [2] Withdraw \n");
            printf("\t [3] View Transactions\n");              
            printf("\t [4] Quit\n");   

        printf("Please select an option: ");
        scanf(" %d", &select);
            getchar();
        switch(select)  //just to use (helps with menu ops)
        {
            case 1: //deposit
                printf("Enter the deposit amount: ");
                    scanf(" %lf", &deposit_amount); //getchar(); 
                if ( deposit_amount < 0){ //check for negative deposit
                    printf("\n\tInvalid deposit amount .\n\n");
                    break;}
                balance = balance + deposit_amount;
                //print running balance
                printf("Running Balance: %.2lf -> %.2lf\n", (balance - deposit_amount), balance);
                //put into array
                T_types[T_Count] = 'D';
                T_Amounts[T_Count] = deposit_amount;
                T_Count ++;
                break;

            case 2: //withdrawl
                printf("Enter the withdraw amount: ");
                    scanf("%lf", &withdraw_amount); //getchar(); 
                //no negawtive withdraws,  no overdraft
                if (( withdraw_amount < 0) || (balance - withdraw_amount < 0)){  
                    printf("\n\tInvalid withdraw amount.\n\n");
                    break;}
                balance = balance - withdraw_amount;
                //print running balance
                printf("Running Balance: %.2lf -> %.2lf\n", (balance + withdraw_amount), balance);
                //put into array
                T_types[T_Count] = 'W';
                T_Amounts[T_Count] = withdraw_amount;  
                T_Count ++;              
                break;

            case 3: //view transactions
                if (T_Count > 0)
                {
                    printf("\nTransactions:\n");
                    for (int i = 1; i <= T_Count; i++)
                    {
                        printf("[%d] \tType: %c\t Amount: %.2lf \n",i, T_types[i - 1], T_Amounts[i - 1]);    
                    }
                }
                else {printf("\nNo Transactions\n");}
                break;    

            case 4:
                printf("\n\tQuiting the menu...\n\n");
                break;  //its going to leave

            default:
                printf("Invalid Choice");
                break;
        }
}while(select != 3 && select != 4); //3 for autograder
    return 0;
}
//gcc -Wall -Wextra brobank.c

/* TODO: declare arrays to hold transaction types (e.g. "Deposit"/
 * "Withdraw") and amounts, plus a count of how many there are 
     //matrices are 2d arrays
        // matrix [row],[column] 
        //indeces start with 0
    T_types //data
    T_Amounts   //data
    T_Count



 TODO: fill in some sample transactions (or read them from the user)   1  Deposit  2  Withdraw  3  View Transactions
 TODO: if there are no transactions, print
 "No transactions this session." and stop
 TODO: loop through the transactions, updating and printing the
 running balance for each one
/

 //basically copy prev task but keep track of transactions 
 */