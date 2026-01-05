#include<stdio.h>
#include<unistd.h>
#include<pthread.h>

void * printpatteren(void * args){
    for(int i=1;i<=4;i++){
    for(int j=1;j<=i;j++){

        printf("%d",j);
        
    }      
      printf("\n");  

    }
    pthread_exit(NULL);
}

int main(){
    pthread_t t1;
    int res=pthread_create(&t1,NULL,printpatteren,NULL);
    if(res!=0){
        printf("Unsuccesfull thread Excution");
        return 0;
    }
    pthread_join(t1,NULL);
    printf("Series Completed Successfully");
    return 0;
}