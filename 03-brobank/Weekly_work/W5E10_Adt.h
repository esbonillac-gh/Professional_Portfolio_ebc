#ifndef ADT_H
#define ADT_H

#define CAPACITY 64
typedef struct {
    int data[CAPACITY];     //this takes data[top]
    int top;                //representative of where we are in the data (tells you where is top plate)
} Stack;

typedef struct { 
    int data[CAPACITY]; 
    int front, 
        rear, 
        count; 
} Queue;

//  stack
void stackInit(Stack *s);
int stackPush(Stack *s, int value);
int stackPop(Stack *s, int *value);
int stackIsEmpty(const Stack *s);
int stackIsFull(const Stack *s);

//queue
void queueInit(Queue *q);
int enqueue(Queue *q, int value);
int dequeue(Queue *q, int *value);
int queueIsEmpty(const Queue *q);
int queueIsFull(const Queue *q);

#endif


/* 
gcc -std=c11 -Wall -Wextra -pedantic -Werror adt.c main.c -o adt
.\adt.exe

*/