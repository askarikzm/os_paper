#include<stdio.h>
#include<pthread.h>
#include<semaphore.h>
#include<stdlib.h>
#include<unistd.h>

int tickets;
sem_t mutex;


/*
sem_t mutex
sem_wait(&mutex)
sem_post(&mutex)
sem_init(&mutex,0,1)
*/

void * seller(void * args){
    int id = *(int *) args; // typecast
    int sold=0;

    while (1)
    {
        sem_wait(&mutex);
        if(tickets>0){
            tickets--;
            sold++;
            printf("Seller %d sold 1 ticke (%d left) \n",id,tickets);
            sem_post(&mutex);
            usleep(100000);
        }
        else{
            sem_post(&mutex);
            break;
        }
    }
    printf("Seller %d noticed all ticket Sold (sold %d )\n",id,sold);
    return NULL;
}

int main(){
    printf("Welcome to booking mangement System \n");
    int n;
    printf("enter the number of sellers:");
    scanf("%d",&n);
    scanf("%d",&tickets);

    pthread_t sellers[n];
    int ids[n];

    sem_init(&mutex,0,1);

    for(int i=0;i<n;i++){
        ids[i]=i;
        pthread_create(&sellers[i],NULL,seller,&ids[i]);
    }
    for(int i=0;i<n;i++){
        pthread_join(sellers[i],NULL);
    }
    sem_destroy(&mutex);
    return 0;
}