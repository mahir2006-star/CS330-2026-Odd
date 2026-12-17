#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#include <assert.h>

// global
int x;

int main (void)
{
   int rc[3]; x = 2;
   rc[0]=100;rc[1]=100;rc[2]=100;
   // create child 1
    rc[0] = fork();
    // error handling 
    if (rc[0] < 0) {
      printf("Error in fork. Aborting\n");
      exit(0);
    } 
    if(rc[0]>0){
     //create child 2
     rc[1]=fork();
     // error handling 
    if (rc[1] < 0) {
      printf("Error in fork. Aborting\n");
      exit(0);
    } 
    }
    if(rc[0]>0 && rc[1]>0){
    // create third child
     rc[2]=fork();
     // error handling 
    if (rc[2] < 0) {
      printf("Error in fork. Aborting\n");
      exit(0);
    } 
    }
    
   // check if it is child 1
    if(rc[0] == 0){
   	x = x + getpid();
   	printf("Child PID: %d, x: %d\n", getpid(), x);
	exit(0);
    }
    // check if it is child 2
    if(rc[1] == 0){
   	x = x + getpid();
   	printf("Child PID: %d, x: %d\n", getpid(), x);
	exit(0);
    }
    // check if it is child 3
    if(rc[2] == 0){
   	x = x + getpid();
   	printf("Child PID: %d, x: %d\n", getpid(), x);
	exit(0);
    }

   // wait for 3 child processes to finish
   if(rc[0]>0 && rc[1]>0 && rc[2]>0){
     wait(NULL);wait(NULL);wait(NULL);
     // parent printf 
     printf("Parent PID: %d, Goodbye: x: %d \n", getpid(), x);
   }
   return 0;
}


