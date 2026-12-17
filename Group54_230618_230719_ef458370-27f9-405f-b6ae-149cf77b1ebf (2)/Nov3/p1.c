#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include <semaphore.h>
#include<string.h>
#include<unistd.h>
FILE *fpr1,*fpr2;
int n,rows,cols,cols2,seed1,seed2,range1,range2;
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
void func1(){
    fpr1=fopen("mat1","w");
    fpr2=fopen("mat2","w");
    srand(seed1);
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++){
            fprintf(fpr1,"%d",genrand(seed1,range1,range2));
            if(j!=(cols-1)){
                fprintf(fpr1," ");
            }
        }
        fprintf(fpr1,"\n");
    }
    fflush(fpr1);
    srand(seed2);
    for(int i=0;i<cols;i++){
        for(int j=0;j<cols2;j++){
            fprintf(fpr2,"%d",genrand(seed2,range1,range2));
            if(j!=(cols2-1)){
                fprintf(fpr2," ");
            }
        }
        fprintf(fpr2,"\n");
    }
    fflush(fpr2);
}

void func2(){
    fpr1=fopen("mat1","r");
    fpr2=fopen("mat2","r");
    readfromfile(mat1,fpr1);
    readfromfile(mat2,fpr2);
    int sum1=0;
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols;j++) sum1+=mat1[i][j];
    }
    int sum2=0;
    for(int i=0;i<cols;i++){
        for(int j=0;j<cols2;j++) sum2+=mat2[i][j];
    }
    printf("sum1=%d\nsum2=%d\n",sum1,sum2);
    fflush(stdout);
    int **prodmat;
    prodmat=malloc(sizeof(int *)*rows);
    for(int i=0;i<rows;i++) prodmat[i]=malloc(sizeof(int)*cols2);

    for(int i=0;i<rows;i++){
        for(int j=0;j<cols2;j++){
            prodmat[i][j]=0;
            for(int k=0;k<cols;k++){
                prodmat[i][j]+=mat1[i][k]*mat2[k][j];
            }
        }
    }
    FILE *fpr3=fopen("matmul","w");
    int sum3=0;
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols2;j++){
            fprintf(fpr3,"%d",prodmat[i][j]);
            if(j!=(cols2-1)){
                fprintf(fpr3," ");
            }
            sum3+=prodmat[i][j];
        }
        fprintf(fpr3,"\n");
    }
    fflush(fpr3);
    printf("sum3=%d\n",sum3);
    fflush(stdout);
    FILE *fpr4=fopen("matmulb","wb");
    for(int i=0;i<rows;i++){
        for(int j=0;j<cols2;j++){
            int *num=malloc(sizeof(int));
            *num=prodmat[i][j];
            fwrite(num,sizeof(int),1,fpr4);
            if(j!=(cols-1)){
                fwrite(" ",1,1,fpr4);
            }
        }
        fwrite("\n",1,1,fpr4);
    }
    fflush(fpr4);
}
int main(int argc,char *argv[]){
    if(argc!=8){
        perror("Incorrect number of arguments");
    }
    // ROWS COLS COLS2 seed1 seed2 range1 range2
    rows=atoi(argv[1]);
    cols=atoi(argv[2]);
    cols2=atoi(argv[3]);
    seed1=atoi(argv[4]);
    seed2=atoi(argv[5]);
    range1=atoi(argv[6]);
    range2=atoi(argv[7]);
    mat1=malloc(sizeof(int *)*rows);
    for(int i=0;i<rows;i++){
        mat1[i]=malloc(sizeof(int)*cols);
    }
    mat2=malloc(sizeof(int *)*cols);
    for(int i=0;i<cols;i++){
        mat2[i]=malloc(sizeof(int)*cols2);
    }
    func1();
    func2();
    return 0;
}