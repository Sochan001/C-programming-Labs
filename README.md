# LAB-2
In this lab, we have done a practical demonstration of how an OS manages, processes and resources. Instead of just writing code that prints boring text, we have written code that interacts with the linux kernel. We have demonstrated the interaction with the linux kernel by doing five task, each presenting different OS insight. 
## Task 1
In the first task, we created a program that runs for 30 seconds using a loop and a function ```sleep()```. <br>
```c
#include <stdio.h>
#include <unistd.h>

int main() {
        printf("I am starting...\n");
        for(int i=1; i<=30;i++) {
                sleep(1);
        }
        printf("I am finished.\n");
        return 0;
}
```
After writing the source code, we compile it using a compiler (such as gcc) using the command: <br>
```bash
gcc task1-alive.c -o task1
```
**Output** <br>
Run  ```task1``` by simply using the command:<br>
```bash
./task1
```
```text
I am starting...
I am finished.
```
To make this interesting, we run the program in the background and  use a second terminal to inspect it while it's alive.
```bash
ps aux | grep task1
```
We get output like:<br>
```text
sochan       520  0.0  0.0   6624  2300 pts/2    S+   07:06   0:00 grep --color=auto task1
```
## Task 2
In the second task, we interacted with the linux kernel to get Process ID (PID) and Parent Process ID (PPID).
```c
#include <stdio.h>
#include <unistd.h>

int main() {
        //Get current Process ID
        pid_t my_pid = getpid();
        //Get Parent Process ID
        pid_t my_ppid = getppid();
        printf("My PID is: %d\n", my_pid);
        printf("My Parent PID is: %d\n", my_ppid);

        printf("Sleeping for 20 seconds...\n");
        sleep(20);
        return 0;
}
```
After writing the source code, we compile it using a compiler (such as gcc) using the command: <br>
```bash
gcc task2-identity.c -o task2
```
**Output**<br>
Run  ```task2``` by simply using the command:<br>
```bash
./task2
```
```text
My PID is: 631
My Parent PID is: 353
Sleeping for 20 seconds...
```
Now, we note the PID and on the second terminal, we verify it using the OS ps command: <br>
```bash
ps -p 631 -o pid,ppid,cmd
```
We get results like: <br>
```text
    PID    PPID CMD
    631     353 ./task2
```
