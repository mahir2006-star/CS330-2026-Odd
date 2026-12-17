#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include<pthread.h>

//struct of data to be passed
struct data{
    long int start,end;
    int *arr;
};

int* fibo_arr;

// function to calculate minimum value among two numbers
int min(int x,int y){
	if(x<y) return x;
	return y;
}

// runner function for creating the thread and computing fibonacci parallely
void *runner2(void *param1) {
    struct data *d=(struct data*)param1;
    long int i=d->start;
    long int j=d->end;
    int *newarr=d->arr;
    if(i>j) return NULL;
    newarr[i]=fibo_arr[i];
    if((i+1)<=j) newarr[i+1]=fibo_arr[i+1];

    // saving the fibonacci numbers to newarr
    for(int k=i+2;k<=j;k++){
        newarr[k]=newarr[k-1]+newarr[k-2];
    }
}
int main (int argc, char *argv[])
{
    // error handling: number of arguments passed should be 3 
    if (argc != 3) {
		fprintf(stderr, "Usage: %s <file>\n", argv[0]);
		exit(EXIT_FAILURE);
	}
    // number of fibonacci numbers
    int N=atoi(argv[1]);
    int num_threads=atoi(argv[2]);
    fibo_arr=malloc(sizeof(int)*N);
    fibo_arr[0]=1;
    fibo_arr[1]=1;
    for(int i=2;i<N;i++) fibo_arr[i]=fibo_arr[i-1]+fibo_arr[i-2];
    for(long int i=0;i<num_threads;i++){
        struct timeval tp_start, tp_end;
        // storing the start time
        gettimeofday(&tp_start, NULL);

        // creating 1 threads, then 2 threads, then 3 threads and so on
        pthread_t* threads=malloc(sizeof(pthread_t)*(i+1));
        int each_thread=N/(i+1);
        int *newarr=malloc(sizeof(int)*N);
        for(int j=0;j<(i+1);j++){
            pthread_t tid; 
            pthread_attr_t attr;
            pthread_attr_init(&attr); 
            struct data* d=malloc(sizeof(struct data));
            // dividing the range for calculation of fibonacci numbers per thread
            d->start=j*each_thread;
            d->end=min(N-1,(j+1)*each_thread-1);
            if(j==(i)) d->end=N-1;
            d->arr=newarr;
            // creating the threads
            pthread_create(threads+j, &attr, runner2, d); 
        }   
        for(long int k=0;k<(i+1);k++){
            // joining the threads created
            int rj = pthread_join(threads[k],NULL);
            if (rj) {
                // error handling: can't join threads
                printf("ERROR; return code from pthread_join() is %d\n", rj);
                exit(-1);
            }
        }
        //storing the end time
        gettimeofday(&tp_end, NULL);
        //printing the output
        for(int i=0;i<N;i++){
            printf("%d ",newarr[i]);
        }
        printf("\n");
        printf("Time : %ld microseconds\n", tp_end.tv_sec*1000000+tp_end.tv_usec - (tp_start.tv_sec*1000000+tp_start.tv_usec));
        printf("\n");
    }
}

