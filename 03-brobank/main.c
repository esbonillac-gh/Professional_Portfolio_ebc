//main.c

#include "bank.h"

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

int main(void)
{
//initilize evreything
    int state, event = 0;
    double balance, data = 0;
    char choice; 
    //*bank_action_names[] [0]D [1]W
    resetTransactions();    //clear old history

    printf("Starting Balance: ");
    if(scanf(" %lf", &data) != 1){exit(1);} //if not succesful leave
        printf("\n");
    brobank_init(&state,&balance, data);

//password loop
while(state == BANK_LOCKED)
{
    if(event != BANK_QUIT)
    {
        event = BANK_ENTER_PIN;

        //reads all posible leftovers
        int c = getchar();  //can hold ascii and EOF
        while (c != '\n' && c != EOF) {c = getchar();}; //eof is no char available
        //can continue if nothing is in the input buffer

        printf("Password: ");//makes sure it works
        if (scanf(" %lf", &data) != 1) 
            {state = BANK_LOCKED;} 
        
    }
    brobank_step(&state,&balance,event,data);

    //if we never changed states ie(wrong password)
    if(state == BANK_LOCKED) 
    {
        printf("Quit?(Y/N): ");

        //reads all posible leftovers
        int c = getchar();  //can hold ascii and EOF
        while (c != '\n' && c != EOF) {c = getchar();}; //eof is no char available
        //can continue if nothing is in the input buffer

        if (scanf(" %c", &choice) == 1)
        {
            choice = toupper(choice); 
            //       choise               T           F
            event = (choice == 'Y') ? (BANK_QUIT) : (event);
        }
        printf("\n");
    }
}

//start loop
while (1)
{
    //if elses to decide events and/or states if need be
    if(state == BANK_MENU)
    {
        printMenu();
    //reads all posible leftovers
        int c = getchar();  //can hold ascii and EOF
        while (c != '\n' && c != EOF) {c = getchar();}; //eof is no char available
        //can continue if nothing is in the input buffer

        printf("Choice: ");
        if (scanf(" %c", &choice) != 1) {state = BANK_ERROR;} //makes sure it works
    
        switch (toupper(choice))
        {
        case 'D':
            event = BANK_SELECT_DEPOSIT;
            break;
        case 'W':
            event = BANK_SELECT_WITHDRAW;
            break;
        case 'Q':
            event = BANK_QUIT;
            data = 0; 
            break;
        case 'B':
            printBalance(balance);
            continue;
        case 'T':
            printf("\nTransactions:\n");
            printTransactions();
            continue;
            break;
        default:
            printf("Invalid choice\n");
            continue; //restart whole loop
        }
    }
    else if(state == BANK_DEPOSIT || state == BANK_WITHDRAW)
    {        
        //reads all posible leftovers
        int c = getchar();  //can hold ascii and EOF
        while (c != '\n' && c != EOF) {c = getchar();}; //eof is no char available
        //can continue if nothing is in the input buffer

        printf("Amount: ");
        //ensure scanf works
        if(scanf(" %lf", &data) == 1) {event = BANK_SUBMIT_AMOUNT;}
        else {state = BANK_ERROR;}
        printf("\n");
    }
    else if(state == BANK_ERROR)
    {
        event = BANK_RESET; //force it 
    }
    else {} //shouldnt occur cuz else if internally handled
    brobank_step(&state, &balance, event, data);
}

}


/*
currently:
    bank cancel not user accesible
    bank reset is forced through
*/ 