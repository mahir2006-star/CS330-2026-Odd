/*****************************************************************************
Adapted from LLNL code
******************************************************************************/
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include<unistd.h>
void *PrintHello(void *threadid)
{
   long taskid;
   taskid = *(long *)threadid;
      sleep(5);
   printf("Hello from thread %ld\n", taskid);

}
int main(int argc, char *argv[])
{
 int NUM_THREADS = atoi(argv[1]);
 pthread_t threads[NUM_THREADS];
 long t;
 for(t=0;t<NUM_THREADS;t++) {
  printf("Creating thread %ld\n", t);
  int rc = pthread_create(&threads[t], NULL, PrintHello, (void *) &t);
  if (rc) {
    printf("ERROR; return code from pthread_create() is %d\n", rc);
    exit(-1);
    }
  }
  for(int i=0;i<t;i++){
    int rj = pthread_join(threads[i],NULL);
    if (rj) {
    printf("ERROR; return code from pthread_join() is %d\n", rj);
    exit(-1);
    }
  }
  return 0;

}
