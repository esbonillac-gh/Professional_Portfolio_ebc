#include <stdio.h>
#include "W4E8_Sort.h"

/* Complete the four required functions. Do not rename them. */

void bubbleSort(int array[], int n)
    /*sort integers smallest to largest (ascending order )using bubble sort
        temp var for each swap
        swapped flag is optional*/
{
    for (int i = 0; i< (n-1); i++)  // i = controls num of passes
    //each pass 'bubbles' the largest remaining element to the end 
    //then repeats until sorted
    {
        for(int j = 0; j <(n -1 - i); j++)  //compares adjacent elements
        // n -1 -i shrinks each pass //skips sorted part(end);   
        {
            //printf("i:%d j:%d \t", i, j);
            if(array[j] > array[j+1]) 
            //compare adjacent
            //if left is greater than right; swap
            {
                int temp = array[j];
                array[j] = array[j+1];
                array[j+1] = temp;
            }
            //printArray(array, n); 
        }
    }
}

void bubbleSortFloats(double arr[], int size)
    //smallest to largest using bubble sort.
    //works for any type that can be compared 
        //dif function for every type
{   
    //num of passes
    for (int pass = 0; pass < (size - 1); pass++)   
    {
        //compares adjacent values
        //largest val bubbles to end of pass
        for (int j = 0; j < (size - 1 - pass); j++)
        {
            if (arr[j] > arr[j + 1])
            {
                double temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void printArray(const int array[], int n)
/* TODO: Print one space between integers and one newline at the end. */
    //constant is read only array (not modify)
{
    for(int i = 0; i < n; i++)
    {
        if (i>0) {printf(" ");}
        printf("%d", array[i]);
    }
    printf("\n");
}

int isSorted(const int array[], int n)
    /* TODO: Return 1 if nondecreasing; otherwise return 0. */
    //ret 0 if unsorted
{
        for (int j = 0; j < (n-1); j++)
            //still n-1 cuz we go to J+1 later
        {
            if (array[j] > array[j + 1])
            //if unsorted 
            {
                return(0);            
            }
            
        }
    return 1;
}

#ifndef UNIT_TEST
int main(void)
{
    int values[] = {10,2,3,8,5,6,8,1,7,4,9};
    int n = (int)(sizeof(values) / sizeof(values[0]));

    printf("Before: ");
    printArray(values, n);
    bubbleSort(values, n);
    printf("After:  ");
    printArray(values, n);

    return 0;
}
#endif
/*
gcc exercise8.c -o exercise8 -std=c11 -Wall -Wextra -pedantic
./exercise8
*/