#include <stdio.h>

int main(void)
{
    //type char is 1 byte 
        //made t hold 1 char or small integer value
        //cuz represents 8 but value so hold less memory
        //using unsigned char so it can hold larger values 

    unsigned char hex = 0;//so i dont start with randoms
    unsigned char p; //position
    unsigned char mask = 0;

    //remember there are 8 bits total
    //7654 3210

while (1) //infinite till we break
{
    printf("\n");
        
    printf("\t\tMenu:\n");
        printf("\t [S] Set\n");
        printf("\t [R] Reset\n");
        printf("\t [F] Flip\n");
        printf("\t [D] Display\n");
        printf("\t [I] Input New Hex\n");
        printf("\t [Q] Quit\n");

    char stor; 
    printf("Please select: ");
        scanf("%c", &stor); //storing ascii value here
        getchar();
        printf("\n");
    
    if ((stor == 'Q') || (stor == 'q')) //has to be q char
        {
        printf("Quiting...\n");
        break;  //leave to return(0)
        }

    //rest of letters
    else if ((stor == 'S') || (stor == 's')) //set
        {
        printf("What bit is being set?: ");
            scanf("%hhu", &p);  //unsigned char
            getchar();
        mask = 1 << p; //put a 1 into position
        hex = hex | mask; //set required bits
            mask = 0; //reset mask so no errors later
        //print the hex to show the result
        printf("\tResult: %hhX\n", hex);
        }  
    else if ((stor == 'R') || (stor == 'r')) //reset
        {
        printf("What bit is being reset?: ");
            scanf("%hhu", &p);
            getchar();
        mask = 1 << p; //put a 1 into position
        hex = hex & (~mask); //hex &= ~(mask) also works
            mask = 0; //reset
        //print results!
        printf("\tResult: %hhX\n", hex);

        }  
    else if ((stor == 'F') || (stor == 'f')) //flip
        {
        printf("What bit is being flipped?: ");
            scanf("%hhu", &p);
            getchar();
        mask = 1 << p; //put a 1 into position
        hex ^= (mask); //xor to flip bits(look at plans for ex)
            mask = 0; //reset
        //print results
        printf("\tResult: %hhX\n", hex);

        }  

    else if ((stor == 'D') || (stor == 'd')) //flip
        {
        //print results
        printf("\tDisplayed Result: %hhX\n", hex);
        }

    else if ((stor == 'I') || (stor == 'i')) //input new hex
        {
        printf("What hex digits?");
            scanf("%hhX",&hex);
            getchar();
        //print result
        printf("\tNew Hex: %hhX\n", hex);

        }  
    else
        {
        printf("\tError!\n");
        }
}
    return 0;
}

