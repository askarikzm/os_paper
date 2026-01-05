#include<stdio.h>
#include<pthread.h>
#include<sys/wait.h>
#include<unistd.h>

#define MAX 5
int buffer[MAX]={0};

int full=0;

pthread_mutex_t m1;

void * producer(void * args){
    int value=1;  
    while(1){
        pthread_mutex_lock(&m1);
        if(full==MAX){
            printf("Buffer is full \n");
        }
        else{
            for(int i=0;i<MAX;i++){
                if(buffer[i]==0){
                    buffer[i]=value;
                    full++;
                    printf("Producer updated value in buffer %d \n",buffer[i]);
                    value++;
                    break;
                }
            }


        }
        pthread_mutex_unlock(&m1);
        sleep(1);
    }
    return NULL;
}

void * Consumer(void * args){
    while(1){
        pthread_mutex_lock(&m1);
        if(full==0){
            printf("Buffer empty consumer wating..\n");
        }
        else{
            for(int i=0;i<MAX;i++){
                if(buffer[i]!=0){
                    printf("Consumed : %d \n ",buffer[i]);
                    buffer[i]=0;
                    full--;
                    break;
                }
            }
        }
      pthread_mutex_unlock(&m1);
        sleep(3);
    }
    return NULL;

}
int main(){
    pthread_t t1;
    pthread_t t2;
    pthread_mutex_init(&m1,NULL);

    pthread_create(&t1,NULL,producer,NULL);
    pthread_create(&t2,NULL,Consumer,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
    
    pthread_mutex_destroy(&m1);

    return 0;


}