# Question 1: The Bank Account Race Condition

Task: Write a C program that simulates a shared bank account.

1) Declare a global integer bank_balance initialized to 1000.
2) Create two threads: Thread A (Depositor) and Thread B (Withdrawer).
3) Thread A must run a loop 100,000 times, adding 10 to bank_balance in each iteration.
4) Thread B must run a loop 100,000 times, subtracting 10 from bank_balance in each iteration.
5) In main(), use pthread_join() to wait for both threads to finish, then print the final bank_balance.

```c
#include <stdio.h>
#include <pthread.h>
int bank_balance = 1000;
// thread A
void *deposit(void *arg)
{
    for (int i = 0; i < 100000; i++) {
        bank_balance = bank_balance + 10;
    }
    return NULL;
}

// Thread B
void *withdraw(void *arg)
{
    for (int i = 0; i < 100000; i++) {
        bank_balance = bank_balance - 10;
    }
    return NULL;
}

int main(void) 
{
    pthread_t depositor, withdrawer;
    
    pthread_create(&depositor, NULL, deposit, NULL);
    pthread_create(&withdrawer, NULL, withdraw, NULL);

    pthread_join(depositor, NULL);
    pthread_join(withdrawer, NULL);

    printf("Final balance: %d\n", bank_balance);
    return 0;

    }
```

After compilation, the result was:

```text
Final balance: -716720
```

Here, our expected balance is 1000. But, our balance turns out to be -716720. This is because of the race condition. A race condition is a bug where the result depends on the timing of two or more threads. The threads race to use the same data, and whoever gets there when changes the answer.

Our initial variable was 1000. And one thread’s task was to add 10 and the other was to subtract 10. Both threads change it, with nothing controlling who goes first. Our result -716720 means far more deposits were lost than withdrawals. 

## Fix: mutex
 
A mutex is a lock. Only the thread that holds it can change the balance. The other thread waits until it is unlocked.
 
```c
#include <stdio.h>
#include <pthread.h>
int bank_balance = 1000;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
// thread A
void *deposit(void *arg)
{
    for (int i = 0; i < 100000; i++) {
        pthread_mutex_lock(&lock);
        bank_balance = bank_balance + 10;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}
// Thread B
void *withdraw(void *arg)
{
    for (int i = 0; i < 100000; i++) {
        pthread_mutex_lock(&lock);
        bank_balance = bank_balance - 10;
        pthread_mutex_unlock(&lock);
 
    }
    return NULL;
}
int main(void) 
{
    pthread_t depositor, withdrawer;
    
    pthread_create(&depositor, NULL, deposit, NULL);
    pthread_create(&withdrawer, NULL, withdraw, NULL);
    pthread_join(depositor, NULL);
    pthread_join(withdrawer, NULL);
    printf("Final balance: %d\n", bank_balance);
    return 0;
}
```
 
## Result after the fix
 
```text
Final balance: 1000
```

# Question 2:The Shared Log Buffer Corruption

Task: Write a C program that simulates multiple threads writing to a shared log buffer.

1) Declare a global character array char log_buffer[50] and a global integer log_index = 0.
2) Create three threads: Thread 1, Thread 2, and Thread 3.
3) Each thread should run a loop 5 times. In each iteration, the thread should:
   - Read the current value of log_index.
   - Write its Thread ID (e.g., ’1’, ’2’, or ’3’) into log_buffer[log_index].
   - Increment log_index by 1.
4) In main(), wait for all threads to finish, then print the final contents of log_buffer and the final value of log_index.

```c
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

char log_buffer[50];   
int log_index = 0;     

void *write_log(void *arg)
{
    char id = *(char *)arg;          

    for (int i = 0; i < 5; i++) {
        int slot = log_index;       
        usleep(100);                 
        log_buffer[slot] = id;      
        log_index = slot + 1;        
    }
    return NULL;
}

int main(void)
{
    pthread_t t1, t2, t3;
    char id1 = '1', id2 = '2', id3 = '3';

    pthread_create(&t1, NULL, write_log, &id1);
    pthread_create(&t2, NULL, write_log, &id2);
    pthread_create(&t3, NULL, write_log, &id3);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    printf("Log buffer: %s\n", log_buffer);
    printf("Final log_index: %d (expected 15)\n", log_index);
    return 0;
}
```

After compilation, the result was:

```
Log buffer: 111112222233333
Final log_index: 15 (expected 15)
```

Here, we expect log_index to be 15, because three threads each write 5 times. But our log_index turns out to be 5, and log_buffer shows only 5 characters, such as 12312. This is because of the race condition.

Our initial log_index was 0, and each thread's task was to read the index, write its ID into that slot and then increase the index by 1. All three threads use the same buffer and index, with nothing controlling who goes first. So two or three threads can read the same index and write into the same slot. The last one overwrites the others, and the index only moves forward once. Our result of 5 means 10 of the 15 log entries were lost.

## Fix: semaphore
 
A semaphore keeps a counter. We start it at 1, so only one thread can enter at a time.
 
- sem_wait takes the pass (1 becomes 0). Other threads must wait.
- sem_post gives the pass back (0 becomes 1).
 
```c
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <semaphore.h>
 
char log_buffer[50];
int log_index = 0;
 
sem_t sem; 
 
void *write_log(void *arg)
{
    char id = *(char *)arg;
 
    for (int i = 0; i < 5; i++) {
 
        sem_wait(&sem);
 
        int slot = log_index;
        usleep(100);
        log_buffer[slot] = id;
        log_index = slot + 1;
 
        sem_post(&sem); 
    }
 
    return NULL;
}
 
int main(void)
{
    pthread_t t1, t2, t3;
    char id1 = '1', id2 = '2', id3 = '3';
 
    sem_init(&sem, 0, 1);  
 
    pthread_create(&t1, NULL, write_log, &id1);
    pthread_create(&t2, NULL, write_log, &id2);
    pthread_create(&t3, NULL, write_log, &id3);
 
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
 
    printf("Log buffer: %s\n", log_buffer);
    printf("Final log_index: %d (expected 15)\n", log_index);
 
    sem_destroy(&sem);
 
    return 0;
}
``` 
## Result after the fix
```bash
Log buffer: 123331132132212
Final log_index: 15 (expected 15)
```
