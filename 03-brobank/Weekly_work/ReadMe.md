- W1E1 Does: Prints a banner.
	Standalone with main()

- W1E2 Does:
	T1: Basic menu and options (D/W/Q).
		Standalone with main()
	T2: Counts the number of 1s and 0s in an 8-digit hex value.
		Standalone with main()

- W2E3 Does: Calculates compound growth and prints the yearly balance.
	Standalone with main()

- W2E4 Does: Uses arrays and switch statements for the general app.
	Standalone with main()

- W3E5 Does:
	.c: Functions for deposit, withdraw, balance, quit, and print balance.
	.h: Function prototypes.
	No main() — library/implementation file.

- W3E6 Does: General app using functions and a do/while loop.
	Prints transactions and writes to files.
	Standalone with main()

- W4E7 Does: General app using functions and a do/while loop.
	.c: Implementation and main()
	.h: Function prototypes.
	Standalone with main()

- W4E8 Does:
	W4E8.c: Sorts transactions, calculates balance, and prints transactions.
	W4E8_Sort.c: Bubble sort, float bubble sort, print array, and is-sorted functions.
	W4E8.h / W4E8_Sort.h: Function prototypes.
	Multifile — W4E8.c and W4E8_Sort.c must be compiled together.

- W5E9 Does:
	.c: Full FSM implementation (initialize, actions, handlers, and steps).
	.h: States, events, and function prototypes.
	Library/implementation file — no standalone main()

- W5E10 Does:
	.c: Initializes the maze, submits test cases, and performs BFS and DFS.
	.h: Enums, structs, and function prototypes.
	.adt.h: Capacity definition.
	Multifile — requires the associated ADT implementation files.

cd .\03-brobank\Weekly_work
gcc -std=c11 -Wall -Wextra -c W1E1.c W1E2_T1.c W1E2_T2.c W2E3.c W2E4.c W3E5.c W3E6.c W4E7.c W4E8.c W4E8_Sort.c W5E9.c W5E10.c