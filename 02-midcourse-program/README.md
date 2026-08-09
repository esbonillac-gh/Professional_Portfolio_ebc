# [W4E7_Mixed_Funcs]

## Overview

It contains several functions that utilize pointers. 
    (Swapping Values, Finding Min/Max of an array, reversing an array, including one created through dynamic memory allocation, finding the largest value, adding one with a reference vs passby value)

## Skills Demonstrated
Using Functions
Pointers
Arrays
Memory Allocation

## Compile and Run

```bash
gcc -std=c11 -Wall -Wextra W4E7_Mixed_Funcs.c -o program
./program
```

## Example
    Exercise 7 - Pointer Power
Test 1: swap
Expected: x=20 y=10
Actual: x=20 y=10
Pass

Test 2: minMax
Expected: min=1, max=9
Actual: min=1 max=9
Pass

Test 4: maxPtr
Expected: point to 9
Actual: point to 9

Test 5: addone
Value
Expected: a = 6
Actual: a =5 
Refrence
Expected: a = 6
Actual: a =6 

Test 6: suming
Result: 20
What is n? 4

Test 3/7:
Values for array: 1 2 9 4

Average: 4 
Reversed array:  4  9  2  1 

## Design and Testing
    I used preset 'known' tests cases to avoid having the user having to manually check evry single function. 
    The reverse array has manual input to show off the memory allocation arrays based on chosen size
