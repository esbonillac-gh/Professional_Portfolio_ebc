//if not defined 
    //prevents duplicate defs 
    //include gaurds, prevent headers from being included more than once in same source file
        //no redefinition errors
#ifndef BANK_H 
#define BANK_H

//type name(param);
    //void type returns nothing
double deposit(double balance, double amount);
double withdraw(double balance, double amount);

int isValidAmount(double amount);

void printBalance(double balance);
void printMenu(void);

#endif //ends conditional compilation
