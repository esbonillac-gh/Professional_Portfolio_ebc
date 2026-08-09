//p5
#include <string.h>
#include "W5E10.h"

//ig we are manually implementing stack/queue and not using functions
void brobank_init(BroBank *bank, int account_count) {
    if (!bank) return; 
    memset(bank, 0, sizeof *bank);  //fill its whole memeory with 0s
    bank->account_count = account_count; 
    bank->p_front = -1; 
    bank->p_rear = -1; 
    bank->undo_top = -1;
}

//enqueue incoming transactions
int brobankSubmit(BroBank *bank, Transaction tx)
//TODO: validate and enqueue transaction. 
{  
//validation
    if (bank == NULL) return 0; //fail

//enqueue pending transaction
    //is it full?
    if(bank->p_count == CAPACITY)
        {return(0);}
    //update rear 
        //increment place (and loop just in case)
    int rear;
    rear = bank->p_rear = (bank->p_rear + 1) % CAPACITY;
    //store data
    bank->pending[rear] = tx; //both are transaction types so it can store
    //inc count
    bank->p_count++; 
    return (1); //? ret 1 for success
}

//dequeue + validate
int brobankProcessNext(BroBank *bank) 
//TODO: dequeue, validate, update balances, push successful undo. 
{  
//dequeue (read from)
    //is it empty?
    if(bank->p_count == 0)
    {return(0);}
    //update front
    int front = bank->p_front = (bank->p_front + 1) % CAPACITY;
    //read + store data
    Transaction read_tx;
    read_tx = bank->pending[front];
    //dec count
    bank->p_count--;

//variables for ez
    int to_put = read_tx.to;         //who im giving
    int take_from = read_tx.from;    //who im taking from
    double amount_ = read_tx.amount; //take amount
//validate   
    //check tx type + validate around that
    switch(read_tx.type)
    {
        case TX_DEPOSIT :
            if (amount_ > 0) {}
            else {return 0;}

            break;
        case TX_WITHDRAW:
            if (amount_ > 0 && amount_ < bank->balances[take_from]) {}
            else {return 0;}
            
            break;
        case TX_TRANSFER:
            if (amount_ > 0 && amount_ < bank->balances[take_from]) {}
            else {return 0;}

            break;
        default:    //shouldn't occur
            return(0);
    }
    
//update balances
    switch(read_tx.type)
    {
        case TX_DEPOSIT :
            bank->balances[to_put] += amount_;
            break;
        case TX_WITHDRAW:
            bank->balances[take_from] -= amount_;
            break;
        case TX_TRANSFER:
            bank->balances[take_from] -= amount_;
            bank->balances[to_put] += amount_;
            bank->graph[take_from][to_put] = 1; //met
            break;
    }

//push successful undo 
    //is it full?
    if(bank->undo_top == CAPACITY)
    {return(0);}
    //update top (pre increment)
    int top = ++(bank->undo_top);   //! had to ensure we actually preincrememnted
    //store info
    bank->undo[top] = read_tx; //store what we read

    return(1); 
}

//pop last success
int brobankUndo(BroBank *bank) 
//TODO: reverse most recent successful transaction. 
{  
//pop recent transaction
    //is it empty
    if(bank->undo_top < 0)
    {return(0);}
    //read info
    Transaction read_tx = bank->undo[bank->undo_top];
    //update top (post dec)
    bank->undo_top--;
//using same var names for ez
    int to_put = read_tx.to;         //who im giving
    int take_from = read_tx.from;    //who im taking from
    double amount_ = read_tx.amount; //take amount
// assmume alr validated   
//undo balances
    switch(read_tx.type)
    {
        case TX_DEPOSIT :
            bank->balances[to_put] -= amount_;
            break;
        case TX_WITHDRAW:
            bank->balances[take_from] += amount_;
            break;
        case TX_TRANSFER:
            bank->balances[take_from] += amount_;
            bank->balances[to_put] -= amount_;
            bank->graph[take_from][to_put] = 0; //never met
            break;
    }
    return(1); //success
}


//since we are only answer posible or no we dont need parents
    /*
    should eventuall add
    ! source + destination should never be neg or greater than account count
    */

int brobankBFS(const BroBank *bank, int source, int destination) 
/* 
TODO: fewest transfer edges. //How many separate src and dst
    //transfer edge is routes between src and dest
    //if graph has a 1, then it
*/
/*
    *Plan 
    source look through [from][]
        follow every [to] unless to = destination

    //inilize   queue (read only so create changable variables)
    //loop
    //dequeue [to]
    //is [][to] = destination
    //search neighbors (there had to be an == 1 )
        //add them to the queue for to
*/
/*
    //counter = 0
    //keep track of visited (spawn as 0s )
    Source_Account (enqueue first)
    //loop (current_account != destination_account)
        dequeue (current_account)   (source in first iteration)
        for()   //basically looping through any posible [to]
        graph[current][i]  
            //if any == 1   put in queue
            //as soon as i put it in queue mark as visited
            //before all check if i is a visited(1)
            ()
        counter++;
*/
{  
//assuming it will never get full
//variables
    if (bank == NULL)
    {return -1;}
    int num_accs = bank->account_count;

    int dist_from_src[num_accs]; //neg1 means never reached
    for (int i = 0; i < num_accs; i++) {dist_from_src[i] = -1;}//fill with neg 1
        /*
        // counting every loop just counds every possible route
        needs to be an array cuz im storing how far every route is from my source
        when/how update is important
            when we discover a NEW account, we copy the current account's distance and add 1. 
            [new_dist] = [old_dist] + 1
            distance[i] = distance[current_account] + 1

        initially everyone is (?) so 0
            source -> a     (transaction exits)
                [a] = [source] + 1
                [a] = + 1           //source is 0 away from source
            a -> b
                [b] = [a] + 1
                [b] = 1 + 1         // all relates back to how far from source
        */
    int visited[BROBANK_MAX_ACCOUNTS] = {0}; //idk why num acc didn't wanna work here
    int current_account; //for the loop
//initilize
    Queue BFS_queue;
    queueInit(&BFS_queue);
    enqueue(&BFS_queue,source);
    visited[source] = 1;    //source needs to marked too
    dist_from_src[source] = 0; //this is begining
//loop
    while(queueIsEmpty(&BFS_queue) != 1)
    {
    //dequeue
        dequeue(&BFS_queue,&current_account);
    //destination?
        if(current_account == destination)
        { break;}
    //search neighbors + validate
        for(int i = 0; i < (num_accs); i++)
        {
            if((bank->graph[current_account][i] == 1)   //trasfer occured
                && (visited[i] != 1))                   //we havent checked said trasfer
            {
                enqueue(&BFS_queue,i);
                visited[i] = 1; 
                //how far is the new account from my current acount?
                dist_from_src[i] = dist_from_src[current_account] + 1 ;
            }
        }
    }
//reached destination

    return(dist_from_src[destination]);
}

int brobankDFS(const BroBank *bank, int source, int destination) 
/* 
TODO: reachability. // can I each dest from src
    doesnt care about distance
*/ 
{ 
//assuming it will never get full
//variables
    if (bank == NULL)
    {return -1;}
    int num_accs = bank->account_count;

    int visited[BROBANK_MAX_ACCOUNTS] = {0}; //idk why num acc didn't wanna work here
    int current_account; //for the loop
//initilize
    Stack DFS_stack;
    stackInit(&DFS_stack);
    stackPush(&DFS_stack,source);
    visited[source] = 1;    //source needs to marked too
//loop
    while(stackIsEmpty(&DFS_stack) != 1)
    {
    //POP
        stackPop(&DFS_stack,&current_account);
    //destination?
        if(current_account == destination)
        { break;}
    //search neighbors + validate
        for(int i = 0; i < (num_accs); i++)
        {
            if((bank->graph[current_account][i] == 1)   //trasfer occured
                && (visited[i] != 1))                   //we havent checked said trasfer
            {
                stackPush(&DFS_stack,i);
                visited[i] = 1; 
            }
        }
    }
//reached destination
    //only cares if we ever hit the destination
    return(visited[destination]);
}

