#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int arr[1000];
int sum_global = 0;
int sum_correct = 0;

void ArrayRandomFill() {
    for (int i = 0; i < 1000; i++) {
        arr[i] = rand() % 5001;
    }
}

void* part1() {
    for (int i = 0; i < 250; i++) {
        sum_global += arr[i];
        usleep(1);
    }
    return NULL;
}

void* part2() {
    for (int i = 250; i < 500; i++) {
        sum_global += arr[i];
        usleep(1);
    }
    return NULL;
}

void* part3() {
    for (int i = 500; i < 750; i++) {
        sum_global += arr[i];
        usleep(1);
    }
    return NULL;
}

void* part4() {
    for (int i = 750; i < 1000; i++) {
        sum_global += arr[i];
        usleep(1);
    }
    return NULL;
}

void correctSum(int *arr) {
    for (int i = 0; i < 1000; i++) {
        sum_correct += arr[i];
    }
}

int main() {
    srand(time(NULL));
    ArrayRandomFill();

    pthread_t t1, t2, t3, t4;

    pthread_create(&t1, NULL, part1, NULL);
    pthread_create(&t2, NULL, part2, NULL);
    pthread_create(&t3, NULL, part3, NULL);
    pthread_create(&t4, NULL, part4, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    pthread_join(t4, NULL);

    printf("Sum of array (WITH RACE CONDITION): %d\n", sum_global);

    correctSum(arr);
    printf("Actual Array sum (Correct): %d\n", sum_correct);

    return 0;
}
