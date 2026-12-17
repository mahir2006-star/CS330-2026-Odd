#include<pthread.h>
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include <sys/time.h>
long int min(long int x,long int y){
    if(x<y) return x;
    return y;
}
struct data{
    long int start,end,thread;
};
long int *sum_arr;
long int sum_2=0;
pthread_mutex_t  mut = PTHREAD_MUTEX_INITIALIZER;
void *runner(void *param);
void *runner2(void *param);
long int method1(char *argv[]){
    long int N=atol(argv[1]),t=atol(argv[2]);
    pthread_t* threads=malloc(sizeof(pthread_t)*t);
    long int el_per_thread=N/t;
    sum_arr = malloc(t*sizeof(long int));
    for(long int i=0;i<t;i++){
        pthread_t tid; 
        pthread_attr_t attr;
        pthread_attr_init(&attr); 
        struct data* d=malloc(sizeof(struct data));
        d->start=(i*(el_per_thread));
        d->end=(min(N-1,(i+1)*(el_per_thread)-1));
        if(i==(t-1)){
            d->end=N-1;
        }
        d->thread=i;
        pthread_create(threads+i, &attr, runner, d); 
    }
    long int sums=0;
    for(long int i=0;i<t;i++){
     int rj = pthread_join(threads[i],NULL);
     if (rj) {
        printf("ERROR; return code from pthread_join() is %d\n", rj);
        exit(-1);
     }
     sums+=sum_arr[i];
    }
    return sums;
}
long int method2(char *argv[]){
    long int N=atol(argv[1]),t=atol(argv[2]);
    pthread_t* threads=malloc(sizeof(pthread_t)*t);
    long int el_per_thread=N/t;
    for(long int i=0;i<t;i++){
        pthread_t tid; 
        pthread_attr_t attr;
        pthread_attr_init(&attr); 
        struct data* d=malloc(sizeof(struct data));
        d->start=(i*(el_per_thread));
        d->end=(min(N-1,(i+1)*(el_per_thread)-1));
        if(i==(t-1)){
            d->end=N-1;
        }
        d->thread=i;
        pthread_create(threads+i, &attr, runner2, d); 
    }
    for(long int i=0;i<t;i++){
     int rj = pthread_join(threads[i],NULL);
     if (rj) {
        printf("ERROR; return code from pthread_join() is %d\n", rj);
        exit(-1);
     }
    }
    return sum_2;
}
int main(int argc, char *argv[]) {
    if (argc != 3) {
      fprintf(stderr, "usage: ./a.out <value> <value>\n");
      exit(1);
    }
    //method 1 using sum array
    struct timeval tp_start, tp_end;
    gettimeofday(&tp_start, NULL);
    long int sums=method1(argv);
    gettimeofday(&tp_end, NULL);
    printf("Sum using Array: %ld\n",sums);
    printf("Time using Array: %ld microseconds\n", tp_end.tv_sec*1000000+tp_end.tv_usec - (tp_start.tv_sec*1000000+tp_start.tv_usec));

    //method 2 using sum array
    gettimeofday(&tp_start, NULL);
    sums=method2(argv);
    gettimeofday(&tp_end, NULL);
    printf("Sum using Lock: %ld\n",sums);
    printf("Time using Lock: %ld microseconds\n", tp_end.tv_sec*1000000+tp_end.tv_usec - (tp_start.tv_sec*1000000+tp_start.tv_usec));

}
void *runner(void *param1) {
    struct data *d=(struct data*)param1;
    long int i=d->start;
    long int j=d->end;
    long int threadid=d->thread;
    long int sum = 0;
    for (; i <= j; i++) {
        sum += i+1;
    }
    sum_arr[(long int)threadid]=sum;
    pthread_exit(0); 
}
void *runner2(void *param1) {
    struct data *d=(struct data*)param1;
    long int i=d->start;
    long int j=d->end;
    long int threadid=d->thread;
    for (; i <= j; i++) {
        pthread_mutex_lock(&mut);
        sum_2 += i+1;
        pthread_mutex_unlock(&mut);
    }
    pthread_exit(0); 
}
