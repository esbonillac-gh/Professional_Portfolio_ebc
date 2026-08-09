#include <stdio.h>

int main(void)
{
    // TODO: Implement the BroBank app.
    unsigned int hex = 0, n = 0; 
        //takes decimal, hex and bit values
    printf("Give 8 digit Hex: ");
        scanf("%x", &hex);
        getchar();
        printf("\n");

    n = hex; //so we save og value
    unsigned int ones = 0, zeros = 0; //clear so no randoms 
    while (n != 0) //same as while(n) 
        {
        n = n & (n-1); //clear out least significant 1
        ones++;
        }
        zeros = 32- ones; //cuz its 32 bits max
        
    //%u for unsigned int
    printf("Original Num: %08X \n", hex); // feild width 8, fill with 0s
    printf("Number of Ones: %u \n", ones);
    printf("Number of Zeroes: %u \n", zeros);
    return 0;
}
