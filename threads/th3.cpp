#include<thread>
#include<iostream>
using namespace std;


void sumArray(int arr[],int size,int &result){
    int sum=0;
    for(int i=0;i<size;i++){
        sum+=arr[i];
    }
    result=sum;
}
int main(){
    int arr[20];

    cout<<"Enter 20 Integers Values \n";
    for(int i=0;i<20;i++){
        cin>>arr[i];
    }
    int totalsum=0;

    thread t1(sumArray,arr,20,ref(totalsum));
    t1.join();

    cout<<"Total Sum is: "<<totalsum<<endl;
    return 0;
}