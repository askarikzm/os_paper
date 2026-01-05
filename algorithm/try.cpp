#include<iostream>
using namespace std;
 // check the work array 
bool intcheck(bool arr[],int size)
{
    for(int i=0;i<size;i++){
        if(arr[i]==false)
        return false;
    }
    return true;
}

int main(){
    int process,resources;
    cout<<"Enter the number of process :"<<endl;
    cin>>process;
    cout<<"Enter number of resources : "<<endl;
    cin>>resources;

    int instance[resources];
    cout<<"enter the number of instances :"<<endl;
    for(int i=0;i<resources;i++){
        cout<<"total number of instance for resource : "<<i+1<<endl;
        cin>>instance[i];
    }
    int allocation_matricx[process][resources];
    int max[process][resources];
    int matrix_need[process][resources];

    cout<<"Enter the allocation matrix"<<endl;
    for(int i=0;i<process;i++){
        for(int j=0;j<resources;j++){
            cin>>allocation_matricx[i][j];
        }
    }

    cout<<"Enter the  max matrix"<<endl;
    for(int i=0;i<process;i++){
        for(int j=0;j<resources;j++){
            cin>>max[i][j];
        }
    }

    cout<<"Filling value in need matrix"<<endl;
    for(int i=0;i<process;i++)
    {
        for(int j=0;j<resources;j++){
            matrix_need[i][j]=max[i][j]-allocation_matricx[i][j];
        }
    }


    int  work[resources];

    // filling the work

     for (int j = 0; j < resources; j++) {
        int allocated_sum = 0;
        for (int i = 0; i < process; i++) {
            allocated_sum += allocation_matricx[i][j];
        }
        work[j] = instance[j] - allocated_sum;
    }
   
    // bool array to track finish

    bool finish[process];
    for(int i=0;i<process;i++){
        finish[i]=false;
    }

    int safe_Sequence[process];
    int idx=0;

    while (!intcheck(finish,process))
    {
        bool found=false;
        for(int i=0;i<process;i++){
            if(finish[i]==false){
                bool canRun=true;
                for(int j=0;j<resources;j++){
                    if(matrix_need[i][j]>work[j])
                    {
                        canRun=false;
                        break;
                    }
                }
                if(canRun){
                    for(int j=0;j<resources;j++)
                    {
                        work[j]+=allocation_matricx[i][j];
                    }
                    safe_Sequence[idx++]=i;
                    finish[i]=true;
                    found=true;
                }
      
            }

        }
        if(!found){
            cout<<"enable to found safe sequence"<<endl;
            return 0;
        }  
    }

    cout<<"Safe Sequence : ";
    for(int i=0;i<process;i++){
        cout<<"P"<<safe_Sequence[i]<<"\t"<<"-->";
    }
    cout<<endl;

    return 0;
}