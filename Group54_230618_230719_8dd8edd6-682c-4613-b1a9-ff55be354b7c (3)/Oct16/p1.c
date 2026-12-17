#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include <semaphore.h>
#include<string.h>
#include<unistd.h>
//declaring and initializing unintialized default variables
int write_count=0;
int range=0,head=0,tail=0;
int seed=0;
int w=0,r=0,read_count=0,sum_tail=0,sum_head=0;
int num_items=0;
int total_sum=0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_read = PTHREAD_MUTEX_INITIALIZER;
struct timeval start, end;
pthread_cond_t c1;
FILE *fp,*fpr;
//generating random number
int randomnumber(){
    int newnum=rand()%(range);
    return newnum;
}
// producer code to generate and push random numbers to file
void* producer(void* arg) {
      while(write_count<num_items){
        // locking mutex for atomicity
            pthread_mutex_lock(&mutex);
            if(write_count<num_items){
                //pushing and flushing output
                fprintf(fp,"%d\n",randomnumber());
                fflush(fp);
                write_count++;
                //signalling c1
                pthread_cond_signal(&c1);
            }
            //unlocking threads
            pthread_mutex_unlock(&mutex);
      }
}
int readfromfile(){
    //reading from file and returning the number on this line
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;
    int number=0;
    if((nread = getline(&line, &len, fpr)) != -1){
        char *token=strtok(line," \n");
        number=atoi(token);
    }
    //printf("%d numberread %d\n",nread,number);
    return number;
}
void* consumer(void* arg) {
    // looping to check if consumer can read from file
    while(read_count<write_count || read_count<num_items){
          //locking from read
          pthread_mutex_lock(&mutex_read);
          while(read_count==write_count && read_count!=num_items){
            //waiting for signal 
            pthread_cond_wait(&c1,&mutex_read);
          }
          // checking if read<write 
          if(read_count<write_count){
            //calculating required values and printing if required
            int number_read=-1;
            number_read=readfromfile();
            if(read_count==0) gettimeofday(&start, NULL);
            read_count++;
            total_sum+=number_read;
            if(read_count<=head) sum_head+=number_read;
            if(read_count==head){
                gettimeofday(&end,NULL);
                long time_taken = (end.tv_sec * 1000000 + end.tv_usec) - (start.tv_sec * 1000000 + start.tv_usec);
                printf("%d %d\n",sum_head,time_taken);
                //fflush(stdout);
            }
            if(read_count>=(num_items-tail+1)){
                sum_tail+=number_read;
            }
            if(read_count==num_items){
                printf("%d\n",sum_tail);
                //fflush(stdout);
                for(int i=0;i<r;i++) pthread_cond_signal(&c1);
            }
          }
          //unlocking mutex
          pthread_mutex_unlock(&mutex_read);
    }
    return NULL;
}

int main(int argc,char*argv[]) {
    //error checking
    if(argc!=8){
        printf("Error Occured\n");
        exit(1);
    }
    // reading from terminal
    w=atoi(argv[1]);
    r=atoi(argv[2]);
    seed=atoi(argv[3]);
    range=atoi(argv[4]);
    num_items=atoi(argv[5]);
    head=atoi(argv[6]);
    tail=atoi(argv[7]);
    //fixing seed
    srand(seed);
    char *str=malloc(sizeof(char)*1000);
    sprintf(str,"output");
    fp = fopen(str,"w");
    fpr = fopen(str,"r");
    pthread_t* producers=malloc(sizeof(pthread_t)*w);
    pthread_t* consumers=malloc(sizeof(pthread_t)*r);
    //creating and join 
    for (long i = 0; i < w; i++) {
        pthread_create(&producers[i], NULL, producer, (void*)i);
    }
    for (long i = 0; i < r; i++) {
        pthread_create(&consumers[i], NULL, consumer, (void*)i);
    }
    
    for (int i = 0; i < w; i++) {
        pthread_join(producers[i], NULL);
    }
    for (int i = 0; i < r; i++) {
        pthread_join(consumers[i], NULL);
    }
    //printing total sum
    printf("%d\n",total_sum);
    return 0;
}