#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>
// changing string argument to numerical form 
int strtonum(char* str){
    int num=0;
    for(int i=0;i<strlen(str);i++){
        bool fine=0;
        // handling to check only valid characters have been used
        for(int j='0';j<='9';j++){
          if(str[i]==j){
             fine=1;
          }
        }
        if(fine==0) return -1;
    	num*=10;
    	num+=str[i]-'0';
    }
    return num;
}
int main(int argc, char *argv[])
{
    // initializing necessary variables
    // storing total number of processes
    int tproc=strtonum(argv[1]);
    if(tproc<=0){
     printf("Error\n");
     exit(1);
    }
    if(argc!=(2*tproc+2)){
     printf("Error\n");
     exit(1);
    }
    // array to store start time
    int *sarr=malloc(tproc*sizeof(int));
    // array to store burst length of processes
    int *burst=malloc(tproc*sizeof(int));
    // array to store end time of processes
    int *earr=malloc(tproc*sizeof(int));
    int size=0;
    for(int i=2;i<argc;i+=2){
       // saving start time from command line arg
       int starttime=strtonum(argv[i]);
       if(starttime<0){
         printf("Error\n");
         exit(1);
       }
       sarr[size]=starttime;
       //saving burst length from command line arg
       int burst_length=strtonum(argv[i+1]);
       if(burst_length<=0){
         printf("Error\n");
         exit(1);
       }
       burst[size]=burst_length;
       size++;
    }
    // processing output as specified
    //0 based indexing for all the processes
    //printing total number of processes
    printf("Total number of processes: %d\n",tproc);
    //printing arrival time and burst length of all incoming processes
    for(int i=1;i<=tproc;i++){
     printf("Process %d Arrival Time: %d Burst Time: %d\n",i-1,sarr[i-1],burst[i-1]);
    }
    printf("\n");
    // initializing current time to 0
    int curtime=0;
    for(int i=0;i<tproc;i++){
      int givenstart=sarr[i];
      // checking if there is time gap between current time and start time of process
      if(givenstart>curtime){
         // making the cpu go to sleep for the time gap
         printf("CPU Idle for %d\n",givenstart-curtime);
         sleep(givenstart-curtime);
         // pushing the current time ahead
         curtime=givenstart;
         // moving back so that loop does not skip any process
         i--;
      }else{
         int proctime=burst[i];
         // forking a child process
         int rc=fork();
         if(rc<0){
          //logging if fork fails and retrying
          printf("Fork Failed !!! Could not create process. Retrying fork\n");
          i--;
          continue;
         }else if(rc==0){
           // child prints its running status and sleeps for burst time length
           printf("Process %d running\n",i);
           sleep(proctime);
           exit(0);
         }else{
           // parent waits to reap the child process
           wait(NULL);
           // pushing current time ahead towards the end of the process
           curtime+=proctime;
           //storing the endtime of the process
           earr[i]=curtime;
         }
      }
    }
    printf("\n");
    //completed bonus task by printing the turnaround time and wait time of each process
    for(int i=0;i<tproc;i++){
     printf("Process %d TA: %d WaitTime: %d\n",i,earr[i]-sarr[i],earr[i]-sarr[i]-burst[i]);
    }
    return 0;
}
