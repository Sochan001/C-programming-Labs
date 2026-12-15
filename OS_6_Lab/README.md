# Function, Process Creation, Execution and Synchronization

## Introduction

In `3_pid.c`, one parent process creates three children with `fork()`. Each child calls `calculate_sum()` with a different pair of integers, prints its result, and exits. The parent then waits for the children before printing its final message. The numbers 1, 2, and 3 in the output are labels passed to `calculate_sum()`. Linux assigns each child its own process ID.

## Learning Objectives

- Trace a successful `fork()` call using its two return values. The child receives zero, and the parent receives the child's process ID.
- Follow each child's `return 0` to explain why only the parent reaches the next `fork()` call.
- Match each child label in the output to the arguments passed to `calculate_sum()`.
- Explain why the order of the child messages can vary and how three `wait(NULL)` calls let the parent report when all three children have exited.

```
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
void calculate_sum(int a, int b, int id) {
        int total = a + b;
        printf("[Child Process %d] Math: %d + %d = %d\n", id, a, b, total);
}

int main() {
        pid_t pid1, pid2, pid3;
        printf("[Parent Process] Forking children to perform parallel calculations...\n\n");

        // Process 1
        pid1 = fork();
        if (pid1 == 0) {
                calculate_sum(100, 55, 1);
                return 0; // Child 1 terminates
        }
        // Process 2
        pid2 = fork();
        if (pid2 == 0) {
                calculate_sum(550, 250, 2);
                return 0; // Child 2 terminates
        }

        // Process 3
        pid3 = fork ();
        if (pid3 == 0) {
                calculate_sum(100, 200, 3);
                return 0; // child 3 terminates
        }

        // Parent waits for all three children to terminate
        wait (NULL) ;
        wait (NULL) ;
        wait (NULL);
        printf("\n[Parent Process] All children finished their work. Exiting. \n");
        return 0;
}
```
In this program, an observation on how a single parent application splits into multiple, independently running memory clones is done. When fork() is called, the kernel creates an identical copy of the caller.
```
gcc 3_pid.c -o 3_pid
```
After compiling, we get the result:
```
./3_pid
[Parent Process] Forking children to perform parallel calculations...

[Child Process 1] Math: 100 + 55 = 155
[Child Process 2] Math: 550 + 250 = 800
[Child Process 3] Math: 100 + 200 = 300

[Parent Process] All children finished their work. Exiting.
```
## Conclusion

The three sums stay the same across successful runs because each child receives a fixed pair of integers. Their messages can appear in a different order from the sample because Linux schedules each child independently. Each successful `wait(NULL)` collects the termination status of one child and discards that status. After the third wait, the parent can print its completion message knowing all three children have finished.
