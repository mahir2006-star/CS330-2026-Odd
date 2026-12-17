#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include <semaphore.h>
#include<string.h>
#include<unistd.h>
FILE *fpr;
int **thinkingtime;
int *philosize;
int n;
int *state;
pthread_t *threads;
sem_t *semaphore;
sem_t global_locker;
int readnfromfile(){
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
int readfromfile(int philo){
    //reading from file and returning the number on this line
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;
    int number=0;
    int index=0;
    if((nread = getline(&line, &len, fpr)) != -1){
        char *token=strtok(line," \n");
        while(token!=NULL){
            number=atoi(token);
            token=strtok(NULL," \n");
            thinkingtime[philo][index]=number;
            index++;
        }
        philosize[philo]=index;
    }
    //printf("%d numberread %d\n",nread,number);
    return number;
}
int test(int id){
    int l=(id-1+n)%n,r=(id+1)%n;
    sem_wait(&global_locker);
    while(state[l]==2 || state[r]==2){
        while(state[l]==2 ){
            sem_post(&global_locker);
            sem_wait(&semaphore[id]);
            sem_wait(&global_locker);
        }
        while(state[r]==2){
            sem_post(&global_locker);
            sem_wait(&semaphore[id]);
            sem_wait(&global_locker);
        }
    }
    sem_post(&global_locker);
    return 1;
}
void get_forks(int id){
    sem_wait(&global_locker);
    state[id]=1;
    sem_post(&global_locker);
    //test if i can acquire lock
    test(id);
    sem_wait(&global_locker);
    state[id]=2;
    sem_post(&global_locker);
}
void put_forks(int id,int chance){
    if(chance==(philosize[id]-1)){
         printf("Philosopher %d is done\n",id+1);
    }
    state[id]=0;
    int l=(id-1+n)%n,r=(id+1)%n;
    sem_wait(&global_locker);
    if(state[l]==1){
        sem_post(&semaphore[l]);
    }
    sem_post(&global_locker);
    sem_wait(&global_locker);
    if(state[r]==1){
        sem_post(&semaphore[r]);
    }
    sem_post(&global_locker);
}
void* handlephilo(void* philo){
    long id = (long)philo;
    for(int i=0;i<philosize[id];i++){
        // sleep 
        state[id]=0;
        printf("Philosopher %d is thinking\n",id+1);
        sleep(thinkingtime[id][i]);
        get_forks(id);
        printf("Philosopher %d is eating\n",id+1);
        sleep(2);
        put_forks(id,i);
    }
   
}
int main(int argc,char *argv[]){
    char *filename=strdup(argv[1]);
    fpr=fopen(filename,"r");
    n=readnfromfile();
    thinkingtime=malloc(sizeof(int*)*n);
    philosize=malloc(sizeof(int)*n);
    state=malloc(sizeof(int)*n);
    threads=malloc(sizeof(int)*n);
    semaphore=malloc(sizeof(sem_t)*n);
    sem_init(&global_locker, 0, 1);
    for(int i=0;i<n;i++){
        sem_init(&semaphore[i], 0, 1);
    }
    for(int i=0;i<n;i++){
        state[i]=0;//thinking
    }
    for(int i=0;i<n;i++){
        thinkingtime[i]=malloc(sizeof(int)*10);
    }
    for(int i=0;i<n;i++){
        readfromfile(i);
    }
    // printf("%d\n",n);
    // for(int i=0;i<n;i++){
    //     for(int j=0;j<philosize[i];j++){
    //         printf("%d ",thinkingtime[i][j]);
    //     }
    //     printf("\n");
    // }
    for (long i = 0; i < n; i++) {
        pthread_create(&threads[i], NULL, handlephilo, (void*)i);
    }
    for (int i = 0; i < n; i++) {
        pthread_join(threads[i], NULL);
    }
    return 0;
}