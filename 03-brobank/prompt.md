# BroBank — AI Assistance / Conversation Summary

I asked chat gpt to summarize the conversation in which I discussed the relavent brobank files. 

The assistance primarily consisted of explaining C concepts, reviewing my own code and comments, helping interpret compiler and autograder errors, and providing conceptual hints when I was stuck. 
I wrote and modified the final implementations myself.


# BroBank — Exercise 9: FSM

## BroBank State Handlers

Reviewed the required state-handler functions:
* Explained why all six handlers use the same function signature.
* This allows the handlers to be stored in the same function-pointer table.
* Discussed the purpose of each parameter:

  * `state` points to the current FSM state.
  * `balance` points to the current bank balance.
  * `event` identifies the input/action.
  * `data` contains additional information such as the PIN or transaction amount.
* Discussed that the handler returns the resulting state.

Discussed creating a table of function pointers for the six states:

## Calling a Function Through a Function Pointer

Discussed the difference between selecting a function pointer and actually calling the function.

Selecting the function:
```c
handler_func[*state]
```
Calling the selected function:

```c
handler_func[*state](state, balance, event, data);
```
* Explained that `*state` is used as the array index because `state` is a pointer to the integer containing the current state.
* Discussed how the state value selects the correct handler from the table.

## `brobank_step()`

Discussed the purpose of `brobank_step()`:

1. Validate the input pointers.
2. Use the current state as the function-pointer-table index.
3. Select the appropriate state handler.
4. Call the handler with the current state, balance, event, and data.
5. Return the resulting state.

The core function-pointer call was:

```c
int next_state = handler_func[*state](state, balance, event, data);
return next_state;
```

## Deposit and Withdrawal State Handlers

Initially, the deposit and withdrawal handlers called their action functions but always transitioned to `BANK_MENU`.

Autograder failures included:

```text
FAIL: submit deposit
FAIL: submit withdraw
FAIL: overdraft enters error
```
Discussed that the handlers needed to check the success/failure value returned by the action function.

## `run_bank_action()`

Discussed the purpose of `run_bank_action()` as a NULL-safe indirect function call.

Its function-pointer parameter has the type:

```c
int (*action)(double *, double)
```

The function can validate its pointers:

```c
if (balance == NULL || action == NULL)
{
    return 0;
}
```

Then call the selected action:

```c
return action(balance, amount);
```

## BroBank Exercise 9 Autograder Debugging

Used the provided E9 test program and PASS/FAIL results to identify specific problems.

The initial failing BroBank tests included:

```text
FAIL: indirect deposit
FAIL: reject overdraft
FAIL: submit deposit
FAIL: submit withdraw
FAIL: overdraft enters error
FAIL: NULL bank is safe
```

Discussed how each failure corresponded to a specific requirement:

* `indirect deposit` → `run_bank_action()` needed to correctly perform the indirect function call.
* `reject overdraft` → the withdrawal validation condition needed to reject withdrawals larger than the balance.
* `submit deposit` → the deposit handler needed to respond to the action result.
* `submit withdraw` → the withdrawal handler needed to respond to the action result.
* `overdraft enters error` → failed withdrawals needed to transition to `BANK_ERROR`.
* `NULL bank is safe` → `brobank_step()` needed to handle a NULL state pointer safely.

The testing process was used to debug the implementation incrementally rather than assuming the code was correct after compilation.

# BroBank — Exercise 10

## BroBank Undo Stack

Discussed how successfully processed transactions are stored in an undo stack.

This is useful for undo functionality because the most recently completed transaction should be the first transaction available to undo.

## BroBank Transfer Graph

Discussed representing account-transfer relationships as a graph.

* An account can be represented as a vertex/node.
* A transfer between two accounts creates an edge.
* The graph represents transfer relationships rather than account balances.


## Transfer Edges

Discussed what a **transfer edge** represents.

If account `A` transfers to account `B`, the graph can contain:

```text
A → B
```

This represents one transfer edge.

If the graph contains:

```text
A → B → C
```

then reaching `C` from `A` requires two transfer edges.

This concept is important for the BFS requirement.

# BroBank BFS

## BFS Purpose

Discussed using BFS to find the minimum number of transfer edges between two accounts.

BFS was chosen because it explores an unweighted graph level by level.

The first time BFS reaches a node, it has found the shortest number of edges from the source.

## BFS Distance Array

Initially considered whether a single counter could represent distance.

Discussed why one counter is insufficient because different accounts can be at different distances from the source.

Instead, discussed using a distance array:

```c
int distance[...];
```

The source starts at:

```c
distance[source] = 0;
```

When an unvisited neighbor is discovered:

```c
distance[i] = distance[current_account] + 1;
```

This allows each account to store its own number of transfer edges from the source.

## BFS Parent and Path Reconstruction

Discussed storing parent information when reconstructing an actual BFS path.

The concept was:

```c
parent[child] = account_that_discovered_child;
```

For example, if the graph contains:

```text
A → B → C
```

the parent information could be:

```text
parent[B] = A
parent[C] = B
```

Following the parent relationships backward allows the path to be reconstructed.

# BroBank DFS

## DFS Purpose

Discussed using DFS to determine whether one account can reach another through the transfer graph.

The main question for DFS is:

```text
"Is there any path from source to destination?"
```

This differs from BFS:

```text
BFS → What is the fewest number of transfer edges?

DFS → Does any route exist?
```

Discussed how DFS explores deeply along one branch before backtracking.

DFS can follow the path deeply before returning to explore another branch.

## DFS Visited Array

Discussed why DFS also requires a `visited` array.

For a graph containing a cycle:

```text
A → B → C
    ↑   ↓
    └───┘
```

DFS could otherwise revisit the same accounts indefinitely.

The visited array prevents an account from being processed repeatedly.

# BroBank BFS vs. DFS

Discussed the distinction between the algorithms in the context of the BroBank requirements.

| Algorithm | BroBank Purpose                                 |
| --------- | ----------------------------------------------- |
| BFS       | Find the fewest transfer edges between accounts |
| DFS       | Determine whether one account can reach another |

The conceptual difference was:

```text
BFS → Queue → shortest number of edges

DFS → deep exploration → reachability
```

## BroBank Memory Initialization

Discussed the use of:

```c
memset(bank, 0, sizeof *bank);
```

to initialize the memory belonging to a `BroBank` structure.

Clarified that `memset()` sets the bytes in the structure to zero.

It does **not** mean that account `0` is deleted or invalid.

Conceptually:

```text
memset(bank, 0, sizeof *bank)
        ↓
all bytes belonging to the BroBank structure
        ↓
set to zero
```

Discussed how this can be useful for initializing arrays, counters, and other fields before assigning required initial values.


# Exercise 10 BroBank Debugging

* Used compiler errors and test failures to identify problems in the BroBank ADT integration.
* Discussed pointer types and the expected ADT interfaces when passing queues, stacks, and graph information.
* Worked through how the queue, stack, graph, BFS, and DFS components should interact rather than treating each one as an isolated assignment.
* Discussed why the graph needs to reflect successful transfer relationships.
* Discussed why BFS requires distance tracking when the requirement is to find the fewest transfer edges.
* Discussed why DFS only needs to establish whether a destination is reachable.
* Discussed how `const BroBank *` affects whether the original BroBank structure can be modified.
* Used ChatGPT primarily for explanations, debugging, conceptual clarification, and interpretation of compiler/autograder feedback rather than copying a complete final implementation.

# Summary of AI Assistance

Throughout the BroBank work, ChatGPT was used as a programming-learning and debugging resource.

The assistance included:

* Explaining C syntax and behavior.
* Explaining pointers and pointer dereferencing.
* Explaining function pointers and function-pointer arrays.
* Explaining finite-state machines.
* Explaining the difference between FSM states and events.
* Reviewing my own comments and code logic.
* Interpreting compiler errors and warnings.
* Interpreting autograder PASS/FAIL results.
* Identifying logical errors in my implementation.
* Explaining deposit and withdrawal validation.
* Explaining indirect function calls.
* Explaining parallel arrays and `strcmp()`.
* Explaining NULL-pointer safety.
* Explaining queues and stacks as ADTs.
* Explaining graph representations.
* Explaining transfer edges.
* Explaining BFS and DFS.
* Explaining shortest-path distance and reachability.
* Explaining visited arrays and parent arrays.
* Explaining how temporary ADT structures can be used with a `const BroBank *`.
* Providing conceptual hints and examples when I was stuck.
* Helping me reason through problems rather than simply providing completed solutions.

I used these explanations to understand, debug, and improve my own code. The final BroBank implementations were written, modified, and tested by me.
