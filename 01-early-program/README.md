# [W1E2_Char_Bits]

## Overview
    It takes Hexadecimal value, and does things with particular bit positions. 
    It can set,clear, or flip particular bits, giving you a new value. 

## Skills Demonstrated
    Masking
    Loops
    Bitwise Operators

## Compile and Run

```bash
gcc -std=c11 -Wall -Wextra W1E2_Char_Bits.c -o program
./program
```

## Example

                Menu:
         [S] Set
         [R] Reset
         [F] Flip
         [D] Display
         [I] Input New Hex
         [Q] Quit
Please select: I

What hex digits?F
        New Hex: F

                Menu:
         [S] Set
         [R] Reset
         [F] Flip
         [D] Display
         [I] Input New Hex
         [Q] Quit
Please select: r

What bit is being reset?: 0
        Result: E

                Menu:
         [S] Set
         [R] Reset
         [F] Flip
         [D] Display
         [I] Input New Hex
         [Q] Quit
Please select: s

What bit is being set?: 0
        Result: F

                Menu:
         [S] Set
         [R] Reset
         [F] Flip
         [D] Display
         [I] Input New Hex
         [Q] Quit
Please select: f

What bit is being flipped?: 3
        Result: 7

                Menu:
         [S] Set
         [R] Reset
         [F] Flip
         [D] Display
         [I] Input New Hex
         [Q] Quit
Please select: q

Quiting...

## What I Learned
    This deals with bitwise logic and operators. It was confusing how to implement flipping the bits until I iteravly went through an example. 

    using xor to flip bits
    hex ^= (mask); // 
                //hexx 0 0 1 1 0 0
                //mask 0 1 1 0 0 0 
                //     0 1 0 1 0 0 // only diffrent bits get flipped with xor

