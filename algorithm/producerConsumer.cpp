#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX 5
int buffer[MAX] = {0};

int full = 0;

pthread_mutex_t mutex;

void* producer(void* arg) {
    int value = 1;

    while (1) {
        pthread_mutex_lock(&mutex);

        if (full == MAX) {
            printf("Buffer full\n");
        } else {
            for (int i = 0; i < MAX; i++) {
                if (buffer[i] == 0) {
                    buffer[i] = value;
                    full++;

                    printf("Produced: %d\n", value);
                    value++;
                    break;
                }
            }
        }

        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
    return NULL;
}

void* consumer(void* arg) {
    while (1) {
        pthread_mutex_lock(&mutex);

        if (full == 0) {
            printf("Buffer empty, consumer waiting...\n");
        } else {
            for (int i = 0; i < MAX; i++) {
                if (buffer[i] != 0) {

                    printf("Consumed: %d\n", buffer[i]);
                    buffer[i] = 0;
                    full--;
                    break;
                }
            }
        }

        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t prodThread, consThread;

    pthread_mutex_init(&mutex, NULL);

    pthread_create(&prodThread, NULL, producer, NULL);
    pthread_create(&consThread, NULL, consumer, NULL);

    pthread_join(prodThread, NULL);
    pthread_join(consThread, NULL);

    pthread_mutex_destroy(&mutex);

    return 0;
}
