#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main(){
    int min=5;
    int max=75;
    int test=1;
    while(test){
    printf("Random number %d \n",(rand()%(max-min+5))+5);
    test++;
    if(test==15){
        break;
    }
    }
    return 0;
}