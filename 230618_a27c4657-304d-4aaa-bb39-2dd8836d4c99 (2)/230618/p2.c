#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<semaphore.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>

int M,N,P,seed,range1,range2,C,T;
double **mata;
int childno=-1;
double *rowsums;
sem_t* global_locker;
double randgen(){
    int number=rand()%(range2-range1+1);
    return (double)(number+range1);
}
void* compute(void *arg){
    int id=(int)arg;
    //printf("%d",id);
    int colstart=id*(N/T);
    int colend=(id+1)*(N/T)-1;
    int rowstart=childno*(M/T);
    int rowend=(childno+1)*(M/T)-1;
    for(int i=rowstart;i<=rowend;i++){
        for(int j=colstart;j<=colend;j++){
            sem_wait(&global_locker[i-rowstart]);
            rowsums[i]+=mata[i][j];
            sem_post(&global_locker[i-rowstart]);
        }
    }
    return NULL;
}
int main(int argc,char *argv[]){
    if(argc!=8){
        fprintf(stderr,"Usage : ./p1 M N seed range1 range2 C T");
        exit(1);
    }
    M=atoi(argv[1]);
    N=atoi(argv[2]);
    seed=atoi(argv[3]);
    range1=atoi(argv[4]);
    range2=atoi(argv[5]);
    C=atoi(argv[6]);
    T=atoi(argv[7]);
    mata=malloc(sizeof(double*)*M);
    for(int i=0;i<M;i++){
        mata[i]=malloc(sizeof(double)*N);
    }
    rowsums=malloc(sizeof(long long int)*M);
    for(int i=0;i<M;i++){
        rowsums[i]=0;
    }
    //Code part A
    srand(seed);
    for(int i=0;i<M;i++){
        //double rowsum=0;
        for(int j=0;j<N;j++){
            double* number=malloc(sizeof(double));
            *number=(double)randgen();
            //printf("%f ",*number);
            mata[i][j]=*number;
            //rowsum+=*number;
        }
        //printf("%f\n",rowsum);
    }


    //Code part b
    global_locker = malloc(sizeof(sem_t)*(M/T));
    for(int i=0;i<(M/T);i++){
        sem_init(&global_locker[i],0,1);
    }

    for(int i=0;i<C;i++){
        int rc=fork();
        childno=i;
        if(rc==0){
            FILE *fpr=fopen("rowsums","wb");
            fseek(fpr,childno*(M/T)*sizeof(double),0);
            pthread_t *threads=malloc(sizeof(pthread_t)*T);
            for(int j=0;j<T;j++){
                pthread_create(&threads[j],NULL,compute,(void *)j);
            }
            for(int j=0;j<T;j++){
                pthread_join(threads[j],NULL);
            }
            for(int j=childno*(M/T);j<(childno+1)*(M/T);j++){
                double *ptr=malloc(sizeof(double));
                *ptr=rowsums[j];
                fwrite(ptr,sizeof(double),1,fpr);
            }
            exit(0);
        }else{

        }
    }
    for(int i=0;i<C;i++){
        wait(NULL);
    }
    //printf("\n");
    FILE *fpr4=fopen("rowsums","rb");
    // for(int i=0;i<M;i++){
    //     double *res=malloc(sizeof(double));
    //     fread(res,sizeof(double),1,fpr4);
    //     printf("%f\n",*res);
    // }
    return 0;
}