# LAB-2

In this lab, we have done a practical demonstration of how an OS manages processes and resources. Instead of just writing code that prints boring text, we have written code that interacts with the linux kernel. We have demonstrated the interaction with the linux kernel by doing five task, each presenting different OS insight.

## Learning Objectives

By the end of this lab, I will be able to:

* Explain how a running C program becomes an OS process, and inspect it from another terminal using `ps`
* Retrieve a process's own PID and its parent's PID (PPID) using `getpid()` and `getppid()`, and confirm them with `ps -p`
* Use `sleep()` to keep a process alive long enough to observe it while it runs
* Demonstrate the meaning of an exit code by returning 0 for success and a non-zero value for failure
* Read input from standard input using `scanf()` and use it to control a program's behavior and exit path
* Connect command-line observation (PID, PPID, exit status) to how the OS actually tracks a running program
   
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
To make this interesting, we ran the program in the background and  use a second terminal to inspect it while it's alive.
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
Now, we noted the PID and on the second terminal, we verified it using the OS ps command: <br>
```bash
ps -p 631 -o pid,ppid,cmd
```
We get results like: <br>
```text
    PID    PPID CMD
    631     353 ./task2
```
## Task 3
In the third task, we demonstrated exit codes and OS feedback.
```c
#include <stdio.h>
int main() {
        int num;
        printf("Enter a number (positive for success, negative for fail): ");
        scanf("%d", &num);
        if (num>0){
                printf("Success\n");
                return 0;
        } else{
                printf("Failure\n");
                return 1;
        }
}
```
After writing the source code, we compile it using a compiler (such as gcc) using the command: <br>
```bash
gcc task3-exit.c -o task3
```
**Output**<br>
Run  ```task3``` by simply using the command:<br>
```bash
./task3
```
```text
Enter a number (positive for success, negative for fail): 4
Success
Enter a number (positive for success, negative for fail): -2
Failure
```

## Task 4
In the fourth task, we made the OS read string from standard input.
```c
#include <stdio.h>

int main(){
        char name[50];
        printf("enter your name:");
        //Read string from standard input
        scanf("%s",name);
        printf("Hello, %s! Welcome to OS class.\n", name);
        return 0;
}
```
After writing the source code, we compile it using a compiler (such as gcc) using the command: <br>
```bash
gcc task4-input.c -o task4
```
**Output**<br>
Run  ```task4``` by simply using the command:<br>
```bash
./task4
```
```text
enter your name:sochan
Hello, sochan! Welcome to OS class.
```

## Task 5
In the last task, we controlled the output on the basis of users choice.
```c
#include <stdio.h>
#include <unistd.h>

int main(){
        int choice;
        //print PID at start
        printf("Current PID:%d\n", getpid());
        printf("Do you want to continue?(1 for yes, 0 for No):");
        scanf("%d",&choice);
        if (choice==1){
                printf("continuing...\n");
                sleep(5);
                return 0; //success
        } else{
                printf("Exiting...\n");
                return 1; //Failure abort
        }
}
```
After writing the source code, we compile it using a compiler (such as gcc) using the command: <br>
```bash
gcc task5-control.c -o task5
```
**Output**<br>
Run  ```task5``` by simply using the command:<br>
```bash
./task5
```
```text
Current PID:532
Do you want to continue?(1 for yes, 0 for No):1
continuing...

Current PID:542
Do you want to continue?(1 for yes, 0 for No):0
Exiting...
```

This lab showed that a C program is not just text running in isolation. It is a process the Linux kernel actively tracks by PID, PPID, and exit status. Using getpid(), getppid(), and sleep() alongside ps gave a direct view of how the OS manages a program from launch to exit, and the exit code exercises made clear that "success" and "failure" are values the OS itself records, not just something printed to the screen.
