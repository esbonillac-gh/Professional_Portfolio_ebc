#include <stdio.h>
#include <stdlib.h>

// Exercise 7 - Pointer Power

//prototype
void swap(int *a, int *b);
void minMax(const int *arr, int n, int *minOut, int *maxOut);
    //*minOut is asking for the memry location to store minout
void reverseArray(int *arr, int n);
int *maxPtr(int *arr, int n);
void addOneValue(int n);
void addOneReference(int *n);

int sumWithPointers(const int *arr, int n);
int runDynamicArrayDemo(void);

//main
#ifndef EX7_NO_MAIN //only compiles if this function is not defined
int main(void)
{
    printf("Exercise 7 - Pointer Power\n");
//swap (works)

    printf("Test 1: swap\n");
        int x = 10, y = 20;
        swap(&x, &y);   //need to be adresses
    printf("Expected: x=20 y=10\n");
    printf("Actual: x=%d y=%d\n", x, y);
    if((x == 20) && (y == 10))
        printf("Pass\n");
    else
        printf("Fail\n");
printf("\n");


//minmax (works)

    printf("Test 2: minMax\n");
        int array[5] = {1,2,3,4,9};
        int min, max; 
        minMax(array,(sizeof(array)/sizeof(array[0])) ,&min,&max );
            //size of aray/ size of element
            //asking  array,n, and where to store  min, max
    printf("Expected: min=1, max=9\n");
    printf("Actual: min=%d max=%d\n", min, max);
    if((min == 1) && (max == 9))
        printf("Pass\n");
    else
        printf("Fail\n");
printf("\n");


//reversearray (works)

    printf("Test 3: reversearray\n");
        int revArr[5] = {1,2,3,4,5};
        reverseArray(revArr, (sizeof(revArr)/sizeof(revArr[0])) );
        reverseArray(NULL,0);
printf("\n");  
 
//maxpnt (works)

    printf("Test 4: maxPtr\n");
        int arr[5] = {3,7,1,9,4};
        int *p = maxPtr(arr,(sizeof(arr)/sizeof(arr[0])) );
    printf("Expected: point to 9\n");
    printf("Actual: point to %d\n", *p);
printf("\n");

//addone (works)

    printf("Test 4/5: addone\n");
        int a = 5;
    printf("Value\n");
        addOneValue(a); //value
        printf("Expected: a = 6\n");
        printf("Actual: a =%d \n", a);
        a = 5;
    printf("Refrence\n");
        addOneReference(&a); //adress
        printf("Expected: a = 6\n");
        printf("Actual: a =%d \n", a);
printf("\n");


//sum (works)

    printf("Test 6: suming\n");
    int sumArr[4] = {2,4,6,8}, result;
    result = sumWithPointers(sumArr,(sizeof(sumArr)/sizeof(sumArr[0])));
    printf("Result: %d\n",result);


/* TODO: Call runDynamicArrayDemo() when ready. */
runDynamicArrayDemo();
return 0;
}
#endif

//functions
void swap(int *a, int *b)   
    //these follow the adress
    //aka *p = x    //&x gets addy
{
/* TODO: Return safely if either pointer is NULL, then swap values. */
    /* Plan:
    if/else
        if null/ret(0)
    *a = x 
    //temp var to store then store there and return
    */
   if ((a == NULL) || (b == NULL))  //check pointer itself
    {return;}
    int temp = *a;
    *a = *b ; //swap values stored
    *b = temp ; 
    return;
}   

void minMax(const int *arr, int n, int *minOut, int *maxOut)
    //we are following adresses here
{
/* TODO: Validate inputs, then write min and max through output pointers. 
    Plan
        iterate through array (arr + n ) via for loop
            //array name is treated like pointer to first elmeent
            //+ n moves to nxt element
        2 temp var min/max
            if arr[i] < min     // min = arr[i]
            if arr[i] > max     // max = arr[i]
            if arr[i] == NULL   //return
    */
    if (arr == NULL || n <= 0 || minOut == NULL || maxOut == NULL)
        {return;}
    int min, max; 
    for (int i = 0; i < n; i++)
    {
        if (i == 0) //first iteration
            {min = max = *arr;} //initialize
        
        //  *(arr + i) value there
        //  arr + i moves pointer (i elements foward)
        if (*(arr + i) < min) //its less than current min
            { min = *(arr + i);}
           
        if (*(arr + i) > max)  //its more than current max
        {max = *(arr + i);}
        //we needed the two to be independent so the loop would check both cases
    }
    //actually place into where we will return 
    *minOut = min;
    *maxOut = max;
}

void reverseArray(int *arr, int n)
    // arr points to the first element of the array.
    // *arr is the value of the first element.
{
/* TODO: Reverse the original array in place. 
    Plan:
    //handle null/zero/one element input
    if *arr = null or n = 0 ret
    //might need a temp variable
        arr[0] = temp
        arr[0] = arr[n-1]
        arr [n-1] = temp
*/
    //if adress is null  
    if ((arr == NULL)||( n <= 0)) return; //1 statement so no {}
    int temp;
   
    for(int i = 0; i < (n/2) ; i ++)     
        //last valid adress is n - 1
        //go halfway or we reloop
    {
        temp = *(arr + i); //get value at position (arr + i)
        *(arr + i) = *(arr + ((n-1) - i));  
        *(arr + ((n-1) - i)) = temp; 
            /*
            theoretical test array size n = 5 { 10 9 8 7 6}
            i = 0
                temp = arr[0] = 10
                arr[0] = arr[4] = 6
                arr[4] = 10
                {6 9 8 7 10}
            i = 1
                temp = arr[1] = 9 
                arr[1] = arr [3] = 7
                arr [3] = 9 
                {6 7 8 9 10}
            i = 2 //less than not eq to
            i = 3+ //we go halfway so we dont do
            */
    }
}

int *maxPtr(int *arr, int n)
{
/* TODO: Return a pointer to the largest element, or NULL for invalid input. 
    Plan:
    temp int to store first
    for loop, then iterate
*/
    //if adress is null  
    if ((arr == NULL)||( n <= 0)) return(NULL); //1 statement so no {}
    int max;
    int *maxPtr; //needs to be an actual pointer
    for(int i = 0; i < n; i++)
    {
        //first iteration
        if (i == 0)
        {
            max = *arr; 
            maxPtr = (arr);
        }
        //next iterations
        if (*(arr + i) > max) //value is greater than prev max
        {
            max = *(arr + i); 
            maxPtr = (arr + i); //goes to next elements 
        }
        else {continue;}
    }
    //*maxPtr = 0;
    return maxPtr; 
}


void addOneValue(int n) //just a test to compare with addoneRef
{
    /* Pass-by-value demonstration: only the local copy changes. */
    n++;
    (void)n;
}
void addOneReference(int *n)
    //*n = x
{
/* TODO: Check n, then increment the caller's value. 
    Plan:
    check if n is valid //not null
    (*n)++ = (x) ++
*/
if ( n == NULL )
{return;}
    (*n)++;
}

//part C
int sumWithPointers(const int *arr, int n)
{
/* TODO:
 * - Return 0 for arr == NULL or n <= 0.
 * - Use pointer traversal only.    //arr +n 
 * - Do not use arr[i] in this function.
 
 why p++ moves to the next int rather than the next byte.
    pointer knows the type that it points to
    so it knows to move by neccesary number of bytes
 */

    //if adress is null  
    if ((arr == NULL)||( n <= 0)) return(0); //1 statement so no {}
    //sum up elements of array
    int result = 0; //initialize
    for (int i = 0; i < n; i++)
    {
        result += *(arr + i);
    }
    return (result);
}

//part d
int runDynamicArrayDemo(void)
{
//TODO:
//1. Read n and reject n <= 0.
    printf("What is n? ");
        int n; 
        scanf("%d", &n);
        printf("\n");
    if (n <= 0) return(0); //1 statement so no {}
/*2. Allocate exactly n integers.
    allocate enough memort to store n integers
        malloc = memory allocation
            always need to free anthing we allocate to prevent mem leaks
            returns a memory location
        n * sizeof()  //n integers
        (size_t) unsigned int type for sizes and mem
            its sim to other type casts (unsigned int)n*/
    int *array = malloc((size_t)n * sizeof(int));
//3. Check malloc() for NULL.
    if (array == NULL) return(0);
//4. Read values and calculate the average.
    int average = 0;
    printf( "Values for array: ");
    for(int i = 0 ; i < n; i++)
    {
       scanf("%d", (array + i)); //store in a mem location
       average += *(array + i);
    }
    printf("\n");
    average = average/n; //int avg rn
    printf("Average: %d \n", average);
//5. Call reverseArray() and print the reversed array.
    reverseArray(array, n);
    printf("Reversed array: ");
    for(int i = 0 ; i < n; i++)
    {
       printf(" %d ", *(array + i));
    }
    printf("\n");

//6. free() exactly once and set the pointer to NULL.
    free; //autograder nitpicking
    array = NULL; 
//
    return 0;
}
