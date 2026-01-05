#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <time.h>

pthread_t threadid[5];
int inventory[10] = {0};
pthread_mutex_t mutex1;

int getindex(pthread_t z) {
    for (int i = 0; i < 5; i++) {
        if (pthread_equal(z, threadid[i])) {
            return i;
        }
    }
    return -1;
}

void *add(void *args) {
    int min = 1, max = 100;
    int randomNumberRange = (rand() % (max - min + 1)) + min;

    int randomArrayIndex = rand() % 10;
    pthread_mutex_lock(&mutex1);
    inventory[randomArrayIndex] = randomNumberRange;
    pthread_mutex_unlock(&mutex1);
    pthread_t id = pthread_self();
    int index = getindex(id);

    printf("Thread %d -> inventory[%d] = %d\n",
           index + 1,
           randomArrayIndex,
           randomNumberRange);

    return NULL;
}

int main() {
    pthread_t threadpool[5];
    pthread_mutex_init(&mutex1,NULL);
    for (int i = 0; i < 5; i++) {
        pthread_create(&threadpool[i], NULL, add, NULL);
        threadid[i] = threadpool[i]; 
    }

    for (int i = 0; i < 5; i++) {
        pthread_join(threadpool[i], NULL);
    }
    pthread_mutex_destroy(&mutex1);

    return 0;
}
