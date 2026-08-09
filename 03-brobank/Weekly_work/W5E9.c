#include "W5E9.h"
#include <string.h>
#include <stdlib.h> // for exit

/* 
    [x] Store the bank state in an int and the balance in a double. 
    [x] From DEPOSIT or WITHDRAW, the handler calls the correct BankAction pointer.
    [x] An invalid amount or overdraft enters BANK_ERROR without changing balance.

    [ ] BANK_RESET returns from ERROR to MENU; BANK_QUIT enters EXIT
    //success = 1    // failure = 0
*/

//  [x] Initialize the state to BANK_LOCKED; PIN 124 opens BANK_MENU.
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

//  [X] Implement deposit_action() and withdraw_action() with validation.
        //ret 1 if S    ret 0 if F
//  [x] Store the action names and action function pointers in two parallel arrays.
        //these arrays exist for this c file only 
    static const char *bank_action_names[] = {"deposit","withdraw", "balance"};

    static int (*bank_actions[])(double *, double) = {deposit_action, withdraw_action, balance_action};
    
int deposit_action(double *balance, double amount) 
// TODO 4B: validate, update balance, and return success/failure. 
{
    if (amount < 0) //if neg amount
    {
        printf("\tDeposit Amount Rejected\n");
        return (0) ;
    }
    
    *balance += amount; 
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
    printf("\tNew Balance: %.2f\n",*balance);
    return (1) ;
}

//  [x] Use strcmp() in find_bank_action(); return NULL for no match.
    /*
    find_bank_actions(string_array, function pointer, count, string)
        string array- should have action names
        function pointers
        count (num of entries in array (2)
        string we are looking for

    function returns a function pointer 
        to smth that will return double* and double
    */
int (
    *find_bank_action(const char *names[],                                 
                       int (*actions[])(double *, double),                 
                       size_t count, const char *name)
    )(double *, double)                        
{
        /*
        array of strings
            const char *names[] = {"deposit", "withdraw"};
        array of function pointers
            int (*actions[])(double *, double) = {deposit_action, withdraw_action};
        */

    for(size_t i = 0; i< count; i++)    //find right index
    {
        //Search the parallel names/actions arrays with strcmp().
            //array name is pointer (if * then points to first element)
        if (strcmp(names[i],name) == 0) //ret 0 is identical
        {
            //Return the matching function pointer, or NULL.
            return actions[i];
        }
    }
    return NULL; 
}


//? wdym 
//  [ ] Use run_bank_action() for a NULL-safe indirect call.
int run_bank_action(double *balance,
                    int (*action)(double *, double), double amount) 
// TODO 4E: validate both pointers, then call action(balance, amount). 
{
    if((balance == NULL) || (action == NULL))
    {
        printf("Error with run_bank_action\n");
        return(0);
    }
    //this calls the action (via the 'action' pointer)
        //at the same time it returns the result of the action
    return action(balance, amount);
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
            { *state = BANK_MENU; }    //switch state
            
            else
                { *state = BANK_LOCKED; }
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
                {*state = BANK_MENU;} 
            else 
                {*state = BANK_ERROR;}
            
            return(*state);
            break;
        case BANK_CANCEL :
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
                {*state = BANK_MENU;} 
            else 
                {*state = BANK_ERROR;}
            return(*state);
            break;
        case BANK_CANCEL :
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
    //
    switch(event)
    {
        case BANK_QUIT :
            exit(0); //exit successfully
            break;
        
        case BANK_CANCEL :
        case BANK_ENTER_PIN :
        case BANK_RESET :
        case BANK_SELECT_DEPOSIT :
        case BANK_SELECT_WITHDRAW :
        case BANK_SUBMIT_AMOUNT :
        default:
            return(*state); //stays the same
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
            return(*state);   //stays the same
            break;
        
    }
}


//  [x] brobank_step() uses *state as the handler-array index and calls the selected function pointer
//  [X] Create a BankStateHandler table in the exact BankState enum order.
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
    if (state == NULL || balance == NULL)   //error
    {   
        printf("\nPointers are NULL\n");
        return(BANK_ERROR);
    } 

//call current handler
    int next_state = handler_func[*state](state,balance, event, data);
    return (next_state);
}

//for the HOME TEST
int balance_action(double *balance, double unused_amount)
{
    (void)unused_amount;
    if(balance == NULL){return 0;}
    else
    {
        printf("Balance: %.2f",*balance);
        return 1; 
    }
}
