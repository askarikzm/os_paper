// Demonstrate how deadlock can occur when multiple threads lock
//  multiple mutexes in
// different orders.

#include<stdio.h>
#include<unistd.h>
#include<pthread.h>

pthread_mutex_t mutex1,mutex2;

void * thread1_func(void * args){
    printf("Thread 1 trying to use the mutex lock no 1 \n");
    pthread_mutex_lock(&mutex1);
    printf("Thread 1 : Mutex 1 is Locked \n");
    sleep(3);
    printf("Thread 1 trying  to use the mutex lock 2 /n");
    pthread_mutex_lock(&mutex2);
    printf("Thread 1 has locked mutex lock 2 \n");
    pthread_mutex_unlock(&mutex1);
    pthread_mutex_unlock(&mutex2);
    return NULL;
}
void * thread2_func(void * args){
    printf("Thread 2 trying to use the mutex to use mutex 1 \n");
    pthread_mutex_lock(&mutex1);
    printf("Thread 2 : Mutex 1 is Locked \n");
    sleep(3);
    printf("Thread 2 trying  to use the mutex lock 2 \n");
    pthread_mutex_lock(&mutex2);
    printf("Thread 2 locked (mutex 2)");
    pthread_mutex_unlock(&mutex1);
    pthread_mutex_unlock(&mutex2);
    return NULL;
}
int main(){
    printf("Deadlock unlock simulation \n");

    pthread_t t1,t2;
    pthread_create(&t1,NULL,thread1_func,NULL);
    pthread_create(&t1,NULL,thread2_func,NULL);

    pthread_mutex_init(&mutex1,NULL);
    pthread_mutex_init(&mutex2,NULL);

    pthread_create(&t1,NULL,thread1_func,NULL);
    pthread_create(&t2,NULL,thread2_func,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);

    pthread_mutex_destroy(&mutex1);
    pthread_mutex_destroy(&mutex2);

    printf("Program finisned \n");

    return 0;
}

