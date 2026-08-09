//bank.h

#ifndef BroBank_W5E9
#define BroBank_W5E9

#include <stddef.h>
#include <stdio.h>
/* Part 4: BroBank FSM constants and functions. */
typedef enum {
    BANK_LOCKED,    //0
    BANK_MENU,      //1
    BANK_DEPOSIT,   //2
    BANK_WITHDRAW,  //3
    BANK_EXIT,      //4
    BANK_ERROR,     //5
    BANK_NUM_STATES //6
} BankState;    

//events that cause changing of states
typedef enum {
    BANK_ENTER_PIN,         //0
    BANK_SELECT_DEPOSIT,    //1
    BANK_SELECT_WITHDRAW,   //2
    BANK_SUBMIT_AMOUNT,     //3
    BANK_CANCEL,            //4
    BANK_QUIT,              //5
    BANK_RESET              //6
} BankEvent;

void brobank_init(int *state, double *balance, double opening_balance);

int deposit_action(double *balance, double amount);
int withdraw_action(double *balance, double amount);

// store next state
int handle_bank_locked(int *state, double *balance, int event, double data);
int handle_bank_menu(int *state, double *balance, int event, double data);
int handle_bank_deposit(int *state, double *balance, int event, double data);
int handle_bank_withdraw(int *state, double *balance, int event, double data);
int handle_bank_exit(int *state, double *balance, int event, double data);
int handle_bank_error(int *state, double *balance, int event, double data);

int brobank_step(int *state, double *balance, int event, double data);

#endif

#ifndef BroBank_W3_W4
#define BroBank_W3_W4

//W3E5
void printBalance(double balance);
void printMenu(void);

//W3E6
void logTransaction(const char type[], double amount, double balance);

//W4E8
void printTransactions();

//written by me
void resetTransactions(void);

#endif