#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include<stdbool.h>
int *buffer;
volatile int count = 0;
int in = 0;
int out = 0;
int N, NUM_ITEMS,NUM_THREADS;
volatile int READ_ITEMS=0;
FILE *fp,*fp1;
volatile bool *waiting;
volatile int locker=0;
struct thread_id{
    int id;
};
// Initializing mutex as per the man page
pthread_mutex_t mut = PTHREAD_MUTEX_INITIALIZER; 
pthread_mutex_t pt = PTHREAD_MUTEX_INITIALIZER; 
int key=0;
int comp_and_swap(volatile int *lock,int oldval,int newnum){
    pthread_mutex_lock(&pt);
    int value=*lock;
    if(value==oldval){
        *lock=newnum;
    }
    pthread_mutex_unlock(&pt);
    return value;
}
void lock(int i){
    waiting[i]=true;
    key=1;
    //printf("%d\n",i);
    while(waiting[i] && key==1){
        key=comp_and_swap(&locker,0,1);
    }
    //rintf("%d\n",i);
    waiting[i]=false;
}
void unlock(int i){
    int j=(i+1)%(NUM_THREADS);
    while(j!=i && !waiting[j]){
        j=(j+1)%(NUM_THREADS);
    }
    if(j==i){
        locker=0;
    }else{
        waiting[j]=false;
    }
}
void* producer(void* arg) {
    struct thread_id* tid=(struct thread_id*)arg;
    int id=tid->id;
    for (int i = 1; i <= NUM_ITEMS; i++) {
        while (1) {
            pthread_mutex_lock(&mut);
            //printf("%d\n",id);
            if (count < N) {
                buffer[in] = i;
                in = (in + 1) % N;
                count++;
                //printf("%d\n",id);
                pthread_mutex_unlock(&mut);
                break; // item appended break spin
            }
            pthread_mutex_unlock(&mut); // Release lock to allow consumer to read
        }
    }
    return NULL;
}

void* consumer(void* arg) {
    struct thread_id* tid=(struct thread_id*)arg;
    int id=tid->id;
    //printf("%d\n",id+1);
    for (int i = 1; i <= NUM_ITEMS; i++) {
        while (READ_ITEMS<NUM_ITEMS) {
            //printf("%d\n",id+1);
            lock(id);
            pthread_mutex_lock(&mut);
            if(printedlines<NUM_ITEMS) {fprintf(fp1,"%d\n",id+1);printedlines++;}
            if (count > 0 && READ_ITEMS<NUM_ITEMS) {
                int item = buffer[out];
                out = (out + 1) % N;
                count--;
                READ_ITEMS++;
                //printf("%d\n",READ_ITEMS);
                fprintf(fp, "%d\n", item);
                //printf("%d\n",id+1);
                unlock(id);
                pthread_mutex_unlock(&mut);
                break; // Item consumed, break spin
            }
            //printf("%d\n",id+1);
            unlock(id); // Release lock to allow producer to write
            pthread_mutex_unlock(&mut);
       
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
    waiting=(bool*)(malloc((NUM_THREADS+1)*sizeof(bool)));
    for(int i=0;i<(NUM_THREADS);i++) waiting[i]=false;
    buffer = (int*)malloc(N * sizeof(int));
    char *str=malloc(sizeof(char)*1000);
    sprintf(str,"output_%d",temp);
    fp = fopen(str,"w");
    fp1 = fopen("thread_order","w");
    pthread_t p;
    struct timeval start, end;
    gettimeofday(&start, NULL);
    struct thread_id p1;
    p1.id=0;
    pthread_create(&p, NULL, producer, &p1);
    pthread_t* pt=malloc(sizeof(pthread_t)*NUM_THREADS);
    int* thread_id_arr = malloc(sizeof(int)*(NUM_THREADS));
    for(int i=0;i<NUM_THREADS;i++){
        struct thread_id* ti=malloc(sizeof(struct thread_id*));
        thread_id_arr[i]=i;
        ti->id=thread_id_arr[i];
        pthread_create(&pt[i],NULL,consumer,ti);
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
