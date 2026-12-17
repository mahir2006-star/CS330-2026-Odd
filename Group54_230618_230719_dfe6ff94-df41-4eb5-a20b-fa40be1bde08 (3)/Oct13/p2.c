#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

int *buffer;
volatile int count = 0;
int in = 0;
int out = 0;
int NUM_PROD, NUM_ITEMS,NUM_THREADS,N;
int READ_ITEMS=0;
FILE *fp;
volatile int current_item=1;
// Initializing mutex as per the man page
pthread_mutex_t mut = PTHREAD_MUTEX_INITIALIZER; 
pthread_cond_t c1,c2;
void* producer(void* arg) {
        while (current_item<=NUM_ITEMS) {
            pthread_mutex_lock(&mut);
            while (count==N && current_item<=NUM_ITEMS){
                pthread_cond_wait(&c1,&mut);
            }
            if (count < N && current_item<=NUM_ITEMS) {
                buffer[in] = current_item;
                current_item++;
                in = (in + 1) % N;
                count++;
                pthread_cond_signal(&c2);
                //pthread_mutex_unlock(&mut);
                //break; // item appended break spin
            }
            pthread_mutex_unlock(&mut); // Release lock to allow consumer to read
        }
    return NULL;
}

void* consumer(void* arg) {
        while (READ_ITEMS<NUM_ITEMS) {
            pthread_mutex_lock(&mut);
            while(count==0 && READ_ITEMS<NUM_ITEMS){
                pthread_cond_wait(&c2,&mut);
            }
            if (count > 0 && READ_ITEMS<NUM_ITEMS) {
                int item = buffer[out];
                out = (out + 1) % N;
                count--;
                READ_ITEMS++;
                //printf("%d\n",READ_ITEMS);
                fprintf(fp, "%d\n", item);
                pthread_cond_signal(&c1);
                //pthread_mutex_unlock(&mut);
                //break; // Item consumed, break spin
            }
            pthread_mutex_unlock(&mut); // Release lock to allow producer to write
        }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: ./a.out <N> <NUM_ITEMS>\n");
        exit(1);
    }
    //input processing and time consumption blocks
    N=atoi(argv[1]);
    NUM_ITEMS = atoi(argv[2]);
    NUM_PROD=atoi(argv[3]);
    NUM_THREADS=atoi(argv[4]);
    char *str=malloc(sizeof(char)*1000);
    sprintf(str,"output_c");
    fp = fopen(str,"w");
    pthread_t p;
    struct timeval start, end;
    gettimeofday(&start, NULL);
    buffer=malloc(sizeof(int)*N);
    pthread_t *prodarr=malloc(sizeof(pthread_t)*NUM_PROD);
    pthread_t* pt=malloc(sizeof(pthread_t)*NUM_THREADS);
    for(int i=0;i<NUM_THREADS;i++){
        pthread_create(&pt[i],NULL,consumer,NULL);
    }
    for(int i=0;i<NUM_PROD;i++){
        pthread_create(&prodarr[i],NULL,producer,NULL);
    }
    for(int i=0;i<NUM_THREADS;i++){
        pthread_join(pt[i],NULL);
    }
    for(int i=0;i<NUM_PROD;i++){
        pthread_join(prodarr[i],NULL);
    }
    gettimeofday(&end, NULL);
    
    long time_taken = (end.tv_sec * 1000000 + end.tv_usec) - (start.tv_sec * 1000000 + start.tv_usec);
    printf("%d %ld\n", READ_ITEMS, time_taken);
    fflush(fp);
    fclose(fp);
    free(buffer);
    return 0;
}