#include <unistd.h>
#include <stdio.h>
#include <sys/time.h>
#define ITER 1000000000

int main(int argc, char *argv[]) 

{
  unsigned int i;
  int count = 0;
  struct timeval tv;
  
  for(i = 0; i < ITER; i++)
  {
          gettimeofday(&tv, NULL);
	  // TASK 1: print only when the iteration count is a multiple of 100
	  count++;
	  if((count%100)==0){
	  printf("%lu sec, %lu usec\n", tv.tv_sec, tv.tv_usec);
	  }
  }

//every process has an ID
      int pid = getpid();
      printf("%d: %d rounds complete\n", pid, ITER);

  return 0;
}
