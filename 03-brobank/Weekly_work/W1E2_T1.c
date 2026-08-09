#include <stdio.h>


int main(void)
{
         double balance = 0 ; //initialize so no randoms
        printf("Enter new balance: ");
            scanf("%lf", &balance);
            getchar(); 
            if (balance < 0) //check for negative balance
                {
                printf("\n\tInvalid balance amount.\n\n");
                return 0; 
                }

    //int loop = 1; //loop control variable
    while ( 1)
    {
        int option = 0; //zero so no randoms
        double deposit_amount = 0, withdraw_amount = 0;
        
        printf("\n");
        
        printf("\t\tMenu:\n");
            printf("\t [1] Deposit Preview\n");
            printf("\t [2] Withdraw Preview\n");
            printf("\t [3] Quit\n");              

        printf("Please select an option: ");
        scanf("%d", &option);
        getchar();
            while (option <= 0 || option > 3) 
                {
                    printf("Invalid option. \nPlease select a valid option: ");
                    scanf("%d", &option); //retry
                        getchar(); 
                    printf("\n");
                }
        printf("\n ");

        if (option == 1)
            {
                printf("\tDeposit Preview:\n");
                printf("Current Balance: %.2f\n", balance);
                
                printf("Enter the deposit amount: ");
                    scanf("%lf", &deposit_amount);
                    getchar(); //eat enter char
                    if ( deposit_amount < 0) //check for negative deposit
                        {
                            printf("\n\tError: Invalid deposit amount .\n\n");
                            continue; // Exit this loop iteration
                        }
                balance = balance + deposit_amount;
                printf("New Balance: %.2f\n", balance);
            }
        else if (option == 2)
            {
                printf("\tWithdraw Preview:\n");
                printf("Current Balance: %.2f\n", balance);
                printf("Enter the withdraw amount: ");
                    scanf("%lf", &withdraw_amount);
                    getchar(); //eat enter char
                    //no negawtive withdraws,  no overdraft
                    if (( withdraw_amount < 0) || (balance - withdraw_amount < 0)) 
                        {
                            printf("\n\tError: Invalid withdraw amount.\n\n");
                            continue; // Exit this loop iteration
                        }
                balance = balance - withdraw_amount;
                printf("New Balance: %.2f\n", balance);
            }
        else if (option == 3)
            {
                printf("\n\tQuiting the menu...\n\n");
                return 0;
            }
    
    }
    return 0;
}
