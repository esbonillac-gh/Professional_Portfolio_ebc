#ifndef EXERCISE9_H
#define EXERCISE9_H

#include <stddef.h>
#include <stdio.h>
/* Part 4: BroBank FSM constants and functions. */
#define BANK_LOCKED 0   
#define BANK_MENU 1 
#define BANK_DEPOSIT 2  
#define BANK_WITHDRAW 3 
#define BANK_EXIT 4 
#define BANK_ERROR 5    

//events that cause changing of states
#define BANK_ENTER_PIN 0
#define BANK_SELECT_DEPOSIT 1
#define BANK_SELECT_WITHDRAW 2
#define BANK_SUBMIT_AMOUNT 3
#define BANK_CANCEL 4
#define BANK_QUIT 5
#define BANK_RESET 6

void brobank_init(int *state, double *balance, double opening_balance);

int deposit_action(double *balance, double amount);
int withdraw_action(double *balance, double amount);

int (*find_bank_action(const char *names[],
                       int (*actions[])(double *, double),
                       size_t count, const char *name))(double *, double);
int run_bank_action(double *balance,
                    int (*action)(double *, double), double amount);

// store next state
int handle_bank_locked(int *state, double *balance, int event, double data);
int handle_bank_menu(int *state, double *balance, int event, double data);
int handle_bank_deposit(int *state, double *balance, int event, double data);
int handle_bank_withdraw(int *state, double *balance, int event, double data);
int handle_bank_exit(int *state, double *balance, int event, double data);
int handle_bank_error(int *state, double *balance, int event, double data);

int brobank_step(int *state, double *balance, int event, double data);

//for home test
int balance_action(double *balance, double unused_amount);
#endif