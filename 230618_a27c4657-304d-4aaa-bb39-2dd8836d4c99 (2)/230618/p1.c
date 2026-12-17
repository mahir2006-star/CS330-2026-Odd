#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<semaphore.h>
int M,N,P,seed1,seed2,range1,range2,T;
int **matb,**mata;
FILE *fpr1,*fpr2,*fpr5;
FILE *fprmatc;
long long int **finalc;
sem_t global_locker;
sem_t* globs;
long long int globalsum=0;
int randgen(){
    int number=rand()%(range2-range1+1);
    return number+range1;
}
int chance=0;
void *compute(void *arg){
    int threadid=(int)arg;
    int start=threadid*(M/T);
    int end=((threadid+1)*(M/T))-1;

    FILE *fpr4=fopen("A.mat","rb");
    fseek(fpr4,threadid*N*sizeof(int),SEEK_SET);
    for(int i=start;i<=end;i++){
        for(int j=0;j<N;j++){
            int *value=malloc(sizeof(int));
            fread(value,sizeof(int),1,fpr4);
            mata[i][j]=*value;
            free(value);
        }
    }
    for(int i=start;i<=end;i++){
        for(int j=0;j<P;j++){
            long long int tempsum=0;
            for(int k=0;k<N;k++){
                tempsum+=((long long int)mata[i][k])*((long long int)matb[k][j]);
            }
            finalc[i][j]=tempsum;
            sem_wait(&global_locker);
            globalsum+=finalc[i][j];
            sem_post(&global_locker);
        }
    }
    sem_wait(&globs[threadid]);
    for(int i=start;i<=end;i++){
        for(int j=0;j<P;j++){
            long long int *number=malloc(sizeof(long long int));
            *number=finalc[i][j];
            fwrite(number,sizeof(long long int),1,fpr5);
        }
    }
    fflush(fpr5);
    sem_post(&globs[threadid+1]);
    fclose(fpr4);
    return NULL;
}
int main(int argc,char *argv[]){
    if(argc!=9){
        fprintf(stderr,"Usage : ./p1 M N P seed1 seed2 range1 range2 T");
        exit(1);
    }
    M=atoi(argv[1]);
    N=atoi(argv[2]);
    P=atoi(argv[3]);
    seed1=atoi(argv[4]);
    seed2=atoi(argv[5]);
    range1=atoi(argv[6]);
    range2=atoi(argv[7]);
    T=atoi(argv[8]);

    //Code part a

    //file A
    fpr1=fopen("A.mat","wb");
    srand(seed1);
    for(int i=0;i<M;i++){
        for(int j=0;j<N;j++){
            int* number=malloc(sizeof(int));
            *number=randgen();
            //printf("%d ",*number);
            fwrite(number,sizeof(int),1,fpr1);
        }
        //printf("\n");
    }
    fflush(fpr1);
    fclose(fpr1);
    //file B
    fpr2=fopen("B.mat","wb");
    srand(seed2);
    for(int i=0;i<N;i++){
        for(int j=0;j<P;j++){
            int* number=malloc(sizeof(int));
            *number=randgen();
            //printf("%d ",*number);
            fwrite(number,sizeof(int),1,fpr2);
        }
        //printf("\n");
    }
    fflush(fpr2);
    fclose(fpr2);
    //Code part b
    mata=malloc(sizeof(int *)*M);
    for(int i=0;i<M;i++){
        mata[i]=malloc(sizeof(int)*N);
    }

    matb=malloc(sizeof(int *)*N);
    for(int i=0;i<N;i++){
        matb[i]=malloc(sizeof(int)*P);
    }
    finalc=malloc(sizeof(long long int*)*M);
    for(int i=0;i<M;i++){
        finalc[i]=malloc(sizeof(long long int)*P);
    }
    for(int i=0;i<M;i++){
        for(int j=0;j<P;j++){
            finalc[i][j]=0;
        }
    }
    globs=malloc(sizeof(sem_t)*(T+1));
    sem_init(&globs[0],0,1);
    for(int i=1;i<(T+1);i++){
        sem_init(&globs[i],0,0);
    }
    FILE *fpr3=fopen("B.mat","rb");
    fpr5 = fopen("C.mat","wb");
    for(int i=0;i<N;i++){
        for(int j=0;j<P;j++){
            int *value=malloc(sizeof(int));
            fread(value,sizeof(int),1,fpr3);
            matb[i][j]=*value;
            free(value);
        }
    }
    sem_init(&global_locker,0,1);
    globalsum=0;
    pthread_t *threads=malloc(sizeof(pthread_t)*T);
    for(int i=0;i<T;i++){
        pthread_create(&threads[i],NULL,compute,(void *)i);
    }
    for(int i=0;i<T;i++){
        pthread_join(threads[i],NULL);
    }
    fflush(fpr5);fclose(fpr5);
    // for(int i=0;i<M;i++){
    //     for(int j=0;j<N;j++){
    //         printf("%d ",mata[i][j]);
    //     }
    //     printf("\n");
    // }

    // for(int i=0;i<N;i++){
    //     for(int j=0;j<P;j++){
    //         printf("%d ",matb[i][j]);
    //     }
    //     printf("\n");
    // }

    //Code part c
    //printf("thread c\n");
    //return 0;
    FILE *fprmatcr=fopen("C.mat","rb");
    long long int sum=0;
    for(int i=0;i<M;i++){
        for(int j=0;j<P;j++){
            long long int *value=malloc(sizeof(long long int));
            fread(value,sizeof(long long int),1,fprmatcr);
            sum+=*value;
            free(value);
        }
        //printf("\n");
    }
    //printf("actual mul\n");
    // long long int asum=0;
    // for(int i=0;i<M;i++){
    //     for(int j=0;j<P;j++){
    //         long long int tsum=0;
    //         for(int k=0;k<N;k++){
    //             tsum+=((long long int)mata[i][k])*((long long int)matb[k][j]);
    //         }
    //         //printf("%lld ",tsum);
    //     }
    //     //printf("\n");
    // }

    //printf("princ\n");

    // for(int i=0;i<M;i++){
    //     for(int j=0;j<P;j++){
    //         +=finalc[i][j];
    //         printf("%lld ",finalc[i][j]);
    //     }
    //     printf("\n");
    // }

    printf("%lld\n",sum);
    free(threads);
    free(mata);
    free(matb);
    return 0;
}