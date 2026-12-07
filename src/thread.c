#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>    
#include <pthread.h>

struct thread_data {
    int id;
    char *text;
};

void *worker(void *arg)
{
    struct thread_data *data = (struct thread_data *)arg;

    printf("Thread %d: got string \"%s\"\n", data->id, data->text);
    pthread_exit(NULL);
}

void *infinite(void *arg)
{
    while (1) {
        int delay = rand() % 3 + 1;
        printf("Thread 4: working sleeping for %d с\n", delay);

        sleep(delay);
    }
    return NULL;   
}

int main(void)
{
    pthread_t workers[3];
    pthread_t thread4;

    struct thread_data data[3] = {
        {1, "String 1"},
        {2, "String 2"},
        {3, "String 3"}
    };

    for (int i = 0; i < 3; i++) {
        pthread_create(&workers[i], NULL, worker, &data[i]);
    }

    pthread_create(&thread4, NULL, infinite, NULL);


    sleep(5);
    printf("Main thread: cancelling thread 4\n");
    pthread_cancel(thread4);

    for (int i = 0; i < 3; i++) {
        pthread_join(workers[i], NULL);
    }

    void *status;
    pthread_join(thread4, &status);
   
    if (status == PTHREAD_CANCELED) {
        printf("Thread 4: PTHREAD_CANCELED\n");
    } else {
        printf("Thread 4: Success finish\n");
    }

    return 0;
}
