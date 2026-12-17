#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#include <assert.h>

int x;

int main (void)
{
   // declaring variables
   int a, rc, *c;
   int *ptr;
   // allocating int dynamically
   c = (int*) malloc(sizeof(int));
   // initializing variables
   a = 1; x = 2; *c = 3;
   // running for loop to spawn 3 processes
   for(int i=0;i<3;i++){
   // spwaning a process
   rc = fork();
   // checking if process is spawned correctly by the os
   if (rc < 0) {
      printf("Error in fork. Aborting\n");
      exit(0);
   }
   // checking if the process is the child process
   if (rc == 0) { 
      // adding process's pid to x
      x+=getpid();
      // printing the result for the child processes
      printf("After fork. I am %d. x=%d . ppid=%d . \n", getpid(),  x,getppid());
   }
   // breaking the loop if it is a child process
   if(rc==0) break;
   else {
   // making the parent wait for the child
    wait(ptr);
   }
   }
   return 0;
}

