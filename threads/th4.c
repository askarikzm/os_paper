#include<stdio.h>
#include<unistd.h>
#include<pthread.h>
int num1=0,num2=0,num3=0;
int largest=0;
int reversed=0;
int sum=0;

void * findlargest(void * args){
    if(num1>num2 && num1>num3){
        largest=num1;
    }
    else if(num2>num1 && num2>num3)
    {
        largest=num2;
    }
    else{
        largest=num3;
    }
    printf("Thread one excution has given the largest number : %d \n",largest );
   pthread_exit(NULL);
}

void * revsese(void * args){
    int temp=largest;
    int reversed=0;
    while (temp>0)
    {
        int digit=temp %10;
        reversed=reversed*10+digit;
        temp/=10;
    }
    printf("[Thread 2] Reversed number = %d\n", reversed);
   pthread_exit(NULL);
}

void * sum_digit(void * args){
   int temp=largest;
   int digit=0;
   while (temp>0)
   {
    digit=temp%10;
    sum+=digit;
    temp/=10;   
   }
   printf("[Thread 3] sum of digit of largest number = %d\n", sum);
   pthread_exit(NULL);
}

int main(){
    pthread_t t1,t2,t3;
    printf("Running main thread\n");
    num1=56;
    num2=76;
    num3=371;

    pthread_create(&t1,NULL,findlargest,NULL);
    pthread_join(t1,NULL);

    pthread_create(&t2,NULL,revsese,NULL);
    pthread_create(&t3,NULL,sum_digit,NULL);

    pthread_join(t2,NULL);
    pthread_join(t3,NULL);  
    
       printf("\nAll threads completed successfully.\n");
   return 0;
}


    


