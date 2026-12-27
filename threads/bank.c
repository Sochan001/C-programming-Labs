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