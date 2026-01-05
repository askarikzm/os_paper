#include<stdio.h>
#include<unistd.h>
#include<pthread.h>

void * printdetails(void * args){
    printf("First Name Last Name \n");
    printf("Class Section \n");
    printf("Air University Islamabad\n");
    pthread_exit(NULL); //exit thread explicitly
}

int main(){
  pthread_t tid;

  int result;

  result=pthread_create(&tid,NULL,printdetails,NULL);
  if(result!=0){
    printf("unable to excute the thread\n");
    return 0;
  }
  pthread_join(tid,NULL);

printf("thread Excution has been finished");

return 0;
}