//Bank_FSM

#include "bank.h"
#include <string.h>
#include <stdlib.h> // for exit

void brobank_init(int *state, double *balance, double opening_balance) 
// TODO 4A: start LOCKED and reject a negative opening balance. 
{
//check pointers
    if(state == NULL || balance == NULL) return;
//initilize
    *state = BANK_LOCKED;
    if (opening_balance < 0)
        {printf("\tError: Opening Balance Rejected\n");}
    else
        {*balance = opening_balance;}
}

static const char *bank_action_names[] = {"deposit","withdraw"};
//static int (*bank_actions[])(double *, double) = {deposit_action, withdraw_action};   // not needed
    
int deposit_action(double *balance, double amount) 
// TODO 4B: validate, update balance, and return success/failure. 
{
    if (amount < 0) //if neg amount
    {
        printf("\tDeposit Amount Rejected\n");
        return (0) ;
    }
    
    *balance += amount; 
    logTransaction(bank_action_names[0], amount, *balance);

    printf("\tNew Balance: %.2f\n",*balance);
    return (1) ;
}

int withdraw_action(double *balance, double amount)
// TODO 4C: reject invalid amounts and overdrafts. 
{
    if ((amount < 0) || (amount > *balance)) //if neg amount or we overdraft
    {
        printf("\tDeposit Amount Rejected\n");
        return (0) ;
    }
    
    *balance -= amount; 
    logTransaction(bank_action_names[1], amount, *balance);

    printf("\tNew Balance: %.2f\n",*balance);
    return (1) ;
}

//  [x] Write one handler for each state: LOCKED, MENU, DEPOSIT, WITHDRAW, EXIT, and ERROR.
int handle_bank_locked(int *state, double *balance, int event, double data)
// data is pottential pin 
// TODO 4F: PIN 124 opens MENU; otherwise remain LOCKED. 
{
    //assume state is locked when in here
    switch(event)
    {
        case BANK_ENTER_PIN :
            if(data == 124) //this is the correct pin
            { 
                printf("\tCorrect!\n");
                *state = BANK_MENU; 
            }    //switch state
            
            else
                { 
                    printf("\tWrong!\n");
                    *state = BANK_LOCKED; 
                }
            return(*state);
            break;
        
        case BANK_QUIT :    
            return(*state = BANK_EXIT); //? does this work
            break;
        case BANK_RESET :
        case BANK_CANCEL :
        case BANK_SELECT_DEPOSIT :
        case BANK_SELECT_WITHDRAW :
        case BANK_SUBMIT_AMOUNT :
        default:
            printf("\tError: Please Provide Password\n");
            *state = BANK_LOCKED;   //stays the same
            (void)*balance;
            return(*state);
            break;
    }
}

int handle_bank_menu(int *state, double *balance, int event, double data) 
// TODO 4G: select deposit/withdraw, quit, or remain in MENU. 
{
    //unused param
    (void)*balance;
    (void)data;
    //
    switch(event)
    {
        case BANK_SELECT_DEPOSIT :
            *state = BANK_DEPOSIT;
            return(*state);
            break;
        case BANK_SELECT_WITHDRAW :
            *state = BANK_WITHDRAW;
            return(*state);
            break;
        case BANK_QUIT :
            *state = BANK_EXIT;
            return(*state);

        case BANK_CANCEL :
        case BANK_RESET :
        case BANK_ENTER_PIN :
        case BANK_SUBMIT_AMOUNT :
        default:
            printf("\tError: Not within valid choices\n");
            return(*state);   //stays the same
            break;
    }
}

int handle_bank_deposit(int *state, double *balance, int event, double data) 
// TODO 4H: submit through deposit_action or cancel to MENU. 
{
    switch(event)
    {
        case BANK_SUBMIT_AMOUNT :
            //check if we were succesful or not
            if(deposit_action(balance, data))   // 1 is success
            {
                *state = BANK_MENU;
                printf("\tSuccessfully Deposited!\n");
            }                 
            else 
            {
                *state = BANK_ERROR;
                printf("\tUnsuccessful Deposit.\n");
            }
            
            return(*state);
            break;
        case BANK_CANCEL :
            printf("\tCanceling.\n");
            *state = BANK_MENU;
            return(*state);
            break;

        case BANK_QUIT :
        case BANK_RESET :
        case BANK_SELECT_DEPOSIT :
        case BANK_SELECT_WITHDRAW :
        case BANK_ENTER_PIN :
        default:
            return(*state);   //stays the same
            break;
    }
}

int handle_bank_withdraw(int *state, double *balance, int event, double data) 
// TODO 4I: submit through withdraw_action or cancel to MENU. 
{
    switch(event)
    {
        case BANK_SUBMIT_AMOUNT :
            if(withdraw_action(balance, data))   // 1 is success
            {
                *state = BANK_MENU;
                printf("\tSuccessfully Withdrawed!\n");
            }  
            else 
            {
                *state = BANK_ERROR;
                printf("\tUnsuccessful Withdraw.\n");
            }
            return(*state);
            break;
        case BANK_CANCEL :
            printf("\tCanceling.\n");
            *state = BANK_MENU;
            return(*state);
            break;

        case BANK_ENTER_PIN :
        case BANK_QUIT :
        case BANK_RESET :
        case BANK_SELECT_DEPOSIT :
        case BANK_SELECT_WITHDRAW :
        default:
            return(*state);   //stays the same
            break;
    }
}

int handle_bank_exit(int *state, double *balance, int event, double data) 
// EXIT is terminal. 
{
    //unused param
    (void)*balance;
    (void)data;
    (void)*state; //terminal :(
    //
    switch(event)
    {
        case BANK_QUIT :
            printf("\n\tQuiting... \n");
            exit(0); //exit successfully
            break;
        
        case BANK_CANCEL :
        case BANK_ENTER_PIN :
        case BANK_RESET :
        case BANK_SELECT_DEPOSIT :
        case BANK_SELECT_WITHDRAW :
        case BANK_SUBMIT_AMOUNT :
        default:
            printf("\tError: State is Terminal\n");
            //return(*state); //stays the same
            exit(1);
            break;
    }
}

int handle_bank_error(int *state, double *balance, int event, double data) 
// TODO 4J: RESET returns to MENU; otherwise remain ERROR. 
{
    //unused param
    (void)*balance;
    (void)data;
    //
    switch(event)
    {
        case BANK_RESET :
            printf("\tReloading...\n");
            *state = BANK_MENU;
            return(*state);
            break;
        
        case BANK_CANCEL :
        case BANK_QUIT :
        case BANK_ENTER_PIN :
        case BANK_SELECT_DEPOSIT :
        case BANK_SELECT_WITHDRAW :
        case BANK_SUBMIT_AMOUNT :
        default:
            printf("\tError: Please Reset\n");
            return(*state);   //stays the same
            break;
        
    }
}


int brobank_step(int *state, double *balance, int event, double data) 
//TODO 4K:
//Create an array of state-handler function pointers in state order.
//Validate the pointers and current state.
//Call the current handler, store the next state, and return it.
{
//making of function prototype  //declare type, pointer, and what it takes
    int (*handler_func[6])(int *, double *, int, double) =
        {   handle_bank_locked,
            handle_bank_menu,
            handle_bank_deposit,
            handle_bank_withdraw,
            handle_bank_exit, 
            handle_bank_error};

//validate pointers and current state
    if (state == NULL || balance == NULL || *state >= BANK_NUM_STATES)   //error
    {   
        printf("\nPointers are NULL\n");
        return(BANK_ERROR);
    } 

//call current handler
    int next_state = handler_func[*state](state,balance, event, data);
    return (next_state);
}


