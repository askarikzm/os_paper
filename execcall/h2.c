#include<stdio.h>
#include<unistd.h>
#include<sys/wait.h>

int main(){
  pid_t pid=fork();
  if(pid==0){
    printf("\n");
    // execl("./test","test",NULL);
    execl("/bin/bash","bash","/Users/syedmuhammadaskari/Desktop/exams_labs/os/bash.sh","./h1",(char *)NULL);
  }
  else if(pid>0){
    wait(NULL);
    printf("\n");
    printf("wow! inside the parent procces\n");
  }
  else{
    printf("error");
  }
  return 0;

}