#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

char log_buffer[50];   
int log_index = 0;     
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
void *write_log(void *arg)
{
    char id = *(char *)arg;          

    for (int i = 0; i < 5; i++) {
        pthread_mutex_lock(&lock);
        int slot = log_index;       
        usleep(100);                 
        log_buffer[slot] = id;      
        log_index = slot + 1;  
        pthread_mutex_unlock(&lock);
      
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
