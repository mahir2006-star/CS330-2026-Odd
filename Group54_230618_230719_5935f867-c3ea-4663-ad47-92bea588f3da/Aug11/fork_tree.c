#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#include <assert.h>
//parent creates child 1 rc1>0 for child1 rc1=0
// parent creates child2 rc2>0 for child2 rc2=0
// child1 creates child3 rc2>0 for child3 rc2=0

// define x globally
int x;

int main (void)
{
   int rc1, rc2, rc3; x = 1;
   
   // child 1 forked
   rc1 = fork();

   // child 2 and grandchild 1 forked
   rc2 = fork();
   
   if (rc1 == 0) {
      x = x + getpid();
      printf("Child 1 or Grandchild 1 PID: %d, x: %d\n", getpid(), x);
   }

   if (rc2 > 0) {
      // How many processes will print this?
      printf("Parent or Child 1 PID: %d, PPID: %d, x: %d\n", getpid(), getppid(), x);
   }
   else {
      printf("Child 2 or Grandchild 1 PID: %d, PPID: %d, x: %d\n", getpid(), getppid(), x);
   }

   // TASK: complete wait
   if(rc1>0){
    wait(NULL);
   }
   if(rc2>0){
    wait(NULL);
   }
   return 0;
}
