#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include <semaphore.h>
#include<string.h>
#include<unistd.h>
FILE *fpr1,*fpr2;
int rows,cols2,seed,number;
int **mat1,**mat2;
int genrand(int seed,int r1,int r2){
    int diff=r2-r1+1;
    int num=rand()%diff;
    num+=r1;
    return num;
}
int readfromfile(int **mat,FILE *fpr){
    //reading from file and returning the number on this line
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;
    int number=0;
    int index=0;
    int lineno=0;
    while((nread = getline(&line, &len, fpr)) != -1){
        char *token=strtok(line," \n");
        while(token!=NULL){
            number=atoi(token);
            token=strtok(NULL," \n");
            mat[lineno][index]=number;
            index++;
        }
        index=0;
        lineno++;
    }
}
int main(int argc,char *argv[]){
    if(argc!=5){
        perror("Incorrect number of arguments");
    }
    // SEED NUMBER ROWS COLS2
    seed=atoi(argv[1]);
    number=atoi(argv[2]);
    rows=atoi(argv[3]);
    cols2=atoi(argv[4]);
    FILE *fpr4=fopen("matmulb","rb");
    srand(seed);
    struct timeval start, end;
    gettimeofday(&start, NULL);
    for(int i=0;i<number;i++){
        int randno = rand()%(rows*cols2); 
        int rowno = randno / cols2;
        int colno= randno % cols2;
        fseek(fpr4,rowno*(sizeof(int)*cols2+cols2)+sizeof(int)*colno+colno,0);
        int *num=malloc(sizeof(int));
        fread(num,sizeof(int),1,fpr4);
        printf("%d\n",randno);
    }
    gettimeofday(&end, NULL);
    long time_taken = (end.tv_sec * 1000000 + end.tv_usec) - (start.tv_sec * 1000000 + start.tv_usec);
    printf("Output time for %d random reads :%ld\n",number,time_taken);
    // sequential
    gettimeofday(&start, NULL);
    for(int i=0;i<number;i++){
        int randno = i;
        int rowno = randno / cols2;
        int colno= randno % cols2;
        fseek(fpr4,rowno*(sizeof(int)*cols2+cols2)+sizeof(int)*colno+colno,0);
        int *num=malloc(sizeof(int));
        fread(num,sizeof(int),1,fpr4);
               printf("%d\n",randno);
    }
    gettimeofday(&end, NULL);
    time_taken = (end.tv_sec * 1000000 + end.tv_usec) - (start.tv_sec * 1000000 + start.tv_usec);
    printf("Output time for 0 to %d element sequential reads :%ld\n",number-1,time_taken);
    return 0;
}