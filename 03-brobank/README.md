# BroBank

## Overview

Brobank is a C banking app. It allows users to deposit,withdraw, view their balance, and view their transaction history. 

## Key Features
- Deposit and Withdraw
    Both check for valid quantities
    If successful, they store their transactions
- Show Balance
    Prints Balance
- View Transactions
    Prints all transactions 

## Technical Highlights

- Modular C (Functions and Diffrent Files)
- File Processing
- Input Validation
- Finite State Machine with states and events
- Enums

## Project Structure

- `main.c`
    Runs the main program
    Initializes and handles user interaction
- `bank.c`
    Contains helper functions for main and the FSM
    Such as dealing with the transactions and printing things
- `Bank_FSM.c`
    Contains all the functions that make the Finite State Machine work
    Including handlers for all the states, and a function allowing successful transitioning of states. 
- `bank.h`
    Holds all the prototypes for the functions in the above files
    Contains state/event definitions
- `sample_input.txt`
- `sample_output.txt`

## Compile and Run

```bash
gcc -Wall -Wextra -std=c11 main.c bank.c Bank_FSM.c -o brobank
./brobank
```


## Example
[Sample Input](sample_input.txt)  
[Sample Output](sample_output.txt)
[Sample Interaction](Whole_interaction.txt)

## Design and Testing

- Major Design Decision
    How I did my main.c file.
        I basically designed around my FSM. All of the decisions were  mostly on how can I make the FSM easy to interact with. Then I would go through it and changing both main and the FSM based if I liked the outcome of the terminal. 
- Test Cases
    Negative Deposit/Withdrawal amounts
    Overdraft amounts
    Invalid Choices
    Incorrect Passwords
    Buggy inputs
- Meaningful Bug Fix
    To test buggy inputs, I will write random phrases into inputs. Sometimes this affects not just the current interactions, but it will leave stuff in the buffer.
    I added a few lines of code (that I could have made into a functions) to fix that. 
    It basically utilizes getchar once, then it tests if we got a '\n' (whats typically in there) and it test if its EOF (has nothing there). 
        If neither of those things are then, it keeps using getchar() until the buffer has nothing. 


## Acknowledgments

[Credit permitted assistance, references, libraries, and AI tools according to course policy.]
I used standard C reference files. I also used my notes, professor powerpoints, and diffrent websites as resources when trying to figure out particular syntax and troubleshooting. 

I also used ChatGPT to help debug and figure out certain logic. 
In depth explanations for how i used it in excercise 10 and 9 (base for new ussauge) can be found in the following link
[Prompt Summary](prompt.md)

