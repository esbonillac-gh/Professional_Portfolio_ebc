#ifndef BROBANK_H
#define BROBANK_H

#include "W5E10_Adt.h"
#define BROBANK_MAX_ACCOUNTS 16

typedef enum { 
    TX_DEPOSIT,     // 0
    TX_WITHDRAW,    // 1
    TX_TRANSFER     // 2
} TransactionType;

typedef struct { 
    TransactionType type; 
    int from, to; 
    double amount; 
} Transaction;

typedef struct {
    double balances[BROBANK_MAX_ACCOUNTS]; 
    int account_count;
    // queue
    Transaction pending[CAPACITY]; 
    int p_front, p_rear, p_count;
    // strut
    Transaction undo[CAPACITY]; 
    int undo_top;     

    //for bfs/dfs              
        //[from][to]
        //if this is never logged, it asumes it never reaches that account
        // if that aray spot has a 1, assume they met
    int graph[BROBANK_MAX_ACCOUNTS][BROBANK_MAX_ACCOUNTS];
} BroBank;

void brobank_init(BroBank *bank, int account_count);

int brobankSubmit(BroBank *bank, Transaction tx);
int brobankProcessNext(BroBank *bank);
int brobankUndo(BroBank *bank);

int brobankBFS(const BroBank *bank, int source, int destination);
int brobankDFS(const BroBank *bank, int source, int destination);

#endif
