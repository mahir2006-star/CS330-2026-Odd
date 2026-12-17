#include<pthread.h>
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include <sys/time.h>
#include<string.h>
struct data{
    long int start,end;
};
long int*arr;
long int N=0;
long int avg=0,maxi=-1e9,mini=1e9;
void *maximum(void *param);
void *minimum(void *param);
void *average(void *param);
int main(int argc, char *argv[]) {
    if (argc != 2) {
      fprintf(stderr, "usage: ./a.out <value> <value>\n");
      exit(1);
    }
    FILE *fp=fopen(argv[1],"r");
    // CHECKING IF FILE COULD BE OPENED SUCCESSFULLY
    if(fp==NULL){
      perror("File could not be opened");
      exit(1);
    }
    char *line=NULL;
    ssize_t len=0;
    // MAINTAINING A 2D ARRAY TO STORE LINES
    int num_lines=1;
    char **lines=malloc(sizeof(char*)*num_lines);
    int lineno=0;
    // STORING LINES FROM THE FILE
    while(getline(&line,&len,fp)!=-1){
        lines[lineno]=strdup(line);
    	lineno++;
    }
    fclose(fp);
    char *tokenizedline=strdup(lines[0]);
    char *tokenizedline2=strdup(lines[0]);
    int numbers=0;
    char *token=strtok(tokenizedline," \n");
    for(int l=0;token!=NULL;l++){
    		numbers++;
    		token=strtok(NULL," \n");
    }
    N=numbers;
    arr=(long int *)malloc(sizeof(long int)*numbers);
    char *token2=strtok(tokenizedline2," \n");
    for(int l=0;token2!=NULL;l++){
    		arr[l]=atoi(token2);
    		token2=strtok(NULL," \n");
    }
    pthread_t p1, p2,p3;
    pthread_create(&p1, NULL, average, NULL);
    pthread_create(&p2, NULL, maximum, NULL);
    pthread_create(&p3, NULL, minimum, NULL);
    pthread_join(p1, NULL);
    pthread_join(p2, NULL);
    pthread_join(p3, NULL);
    printf("Average :%d\n",avg);
    printf("Minimum :%d\n",mini);
    printf("Maximum :%d\n",maxi);
}
void *average(void *param1) {
    long int sum = 0;
    for (int i=0; i < N; i++) {
        sum += arr[i];
    }
    avg=sum/N;
    pthread_exit(0); 
}
void *maximum(void *param1) {
    for (int i=0; i <N; i++) {
        if(arr[i]>maxi) maxi=arr[i];
    }
    pthread_exit(0); 
}
void *minimum(void *param1) {
    for (int i=0; i <N; i++) {
        if(arr[i]<mini) mini=arr[i];
    }
    pthread_exit(0); 
}
