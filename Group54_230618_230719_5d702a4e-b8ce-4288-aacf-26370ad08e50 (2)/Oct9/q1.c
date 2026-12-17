#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

int *buffer;
volatile int count = 0;
int in = 0;
int out = 0;
int N, NUM_ITEMS,NUM_THREADS;
int READ_ITEMS=0;
FILE *fp;

// Initializing mutex as per the man page
pthread_mutex_t mut = PTHREAD_MUTEX_INITIALIZER; 

// NUMBER TO STRING CONVERTER
char *numtostr(int num){
     int len=0;
     int orignum=num;
     // COUNTING STRLENGTH OF NUMBER 
     while(num){
      num/=10;
      len++;
     }
     char *result=malloc((len+1)*sizeof(char));
     // PUSHING TO AN ARRAY
     result[len]='\0';
     while(orignum){
       int chars=orignum%10;
       result[len-1]=chars+'0';
       orignum/=10;
       len--;
     }
     return result;
}

void* producer(void* arg) {
    for (int i = 1; i <= NUM_ITEMS; i++) {
        while (1) {
            pthread_mutex_lock(&mut);
            if (count < N) {
                buffer[in] = i;
                in = (in + 1) % N;
                count++;
                pthread_mutex_unlock(&mut);
                break; // item appended break spin
            }
            pthread_mutex_unlock(&mut); // Release lock to allow consumer to read
        }
    }
    return NULL;
}

void* consumer(void* arg) {
    for (int i = 1; i <= NUM_ITEMS; i++) {
        while (READ_ITEMS<NUM_ITEMS) {
            pthread_mutex_lock(&mut);
            if (count > 0) {
                int item = buffer[out];
                out = (out + 1) % N;
                count--;
                READ_ITEMS++;
                //printf("%d\n",READ_ITEMS);
                fprintf(fp, "%d\n", item);
                pthread_mutex_unlock(&mut);
                break; // Item consumed, break spin
            }
            pthread_mutex_unlock(&mut); // Release lock to allow producer to write
        }
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: ./a.out <N> <NUM_ITEMS>\n");
        exit(1);
    }
    //input processing and time consumption blocks
    N = atoi(argv[1]);
    NUM_ITEMS = atoi(argv[2]);
    NUM_THREADS=atoi(argv[3]);
    buffer = (int*)malloc(N * sizeof(int));
    char *str=malloc(sizeof(char)*1000);
    sprintf(str,"output_%d",NUM_THREADS);
    fp = fopen(str,"w");
    pthread_t p;
    struct timeval start, end;
    gettimeofday(&start, NULL);
    pthread_create(&p, NULL, producer, NULL);
    pthread_t* pt=malloc(sizeof(pthread_t)*NUM_THREADS);
    for(int i=0;i<NUM_THREADS;i++){
        pthread_create(&pt[i],NULL,consumer,NULL);
    }
    
    pthread_join(p, NULL);
    for(int i=0;i<NUM_THREADS;i++){
        pthread_join(pt[i],NULL);
    }
    gettimeofday(&end, NULL);
    
    long time_taken = (end.tv_sec * 1000000 + end.tv_usec) - (start.tv_sec * 1000000 + start.tv_usec);
    printf("%d %ld\n", READ_ITEMS, time_taken);
    fflush(fp);
    fclose(fp);
    free(buffer);
    return 0;
}
