// From man page of getline
//
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include <sys/time.h>
#include<pthread.h>
#include<unistd.h>
//struct of data to be passed
struct data{
    long int start,end,thread;
};
// minimum of two numbers
int min(int x,int y){
	if(x<y) return x;
	return y;
}
//comparing two numbers 
static int cmp(const void *p1, const void *p2)
{
 if (*(const int *)p1 > *(const int *)p2) return 1;
 if (*(const int *)p1 < *(const int *)p2) return -1;
 return 0; 
}
// global new array 
int *newarr;
// running the thread function
void *runner2(void *param1) {
    struct data *d=(struct data*)param1;
    long int i=d->start;
    long int j=d->end;
    if(d->start<=d->end){
		int len=d->end-d->start+1;
		qsort(newarr+d->start,len,sizeof(int),cmp);
	}
}
int
main(int argc, char *argv[])
{
	FILE *stream;
	char *line = NULL;
	size_t size = 0;
	ssize_t nread;
	//error handling to count number of arguments
	if (argc != 3) {
		fprintf(stderr, "Usage: %s <file>\n", argv[0]);
		exit(EXIT_FAILURE);
	}
	//storing initial variables
	int num_threads=atoi(argv[2]);
	int *start=malloc(sizeof(int)*num_threads);
	int *end=malloc(sizeof(int)*num_threads);
	int lines=0;
	//opening the file
	stream = fopen(argv[1], "r");
	if (stream == NULL) {
		perror("fopen");
		exit(EXIT_FAILURE);
	}
	// counting number of lines
	while ((nread = getline(&line, &size, stream)) != -1) {
		lines++;
	}
	//freeing memory
	free(line);
	fclose(stream);
	// new
	// creating data structures for storing lines and their numbers
	int** numbers=malloc(sizeof(int*)*lines);
	int *numbers_each_line=malloc(sizeof(int)*lines);
	line=NULL;
	size=0;
	stream = fopen(argv[1], "r");
	if (stream == NULL) {
		perror("fopen");
		exit(EXIT_FAILURE);
	}
	int index=0;
	int total_count=0;
	//reading the lines and storing them properly 
	while ((nread = getline(&line, &size, stream)) != -1) {
		char *dupline=strdup(line);
		char *token=strtok(line," \n");
		int count_nums=0;
		while(token!=NULL){
			count_nums++;
			token=strtok(NULL," \n");
		}
		numbers_each_line[index]=count_nums;
		numbers[index]=malloc(sizeof(int)*count_nums);
		token=strtok(dupline," \n");
		int counter=0;
		while(token!=NULL){
			int number=atoi(token);
			//printf("%d ",number);
			numbers[index][counter]=number;
			counter++;
			total_count++;
			token=strtok(NULL," \n");
		}
		//printf("\n");
		index++;
	}
	//freeing resources
	free(line);
	fclose(stream);
	//flattening the array
	newarr=malloc(sizeof(int)*total_count);
	int iter=0;
	for(int i=0;i<lines;i++){
		for(int j=0;j<numbers_each_line[i];j++){
			newarr[iter]=numbers[i][j];iter++;
		}
	}
	//storing the start and end of each thread 
	int lines_to_each=lines/num_threads;
	int currentindex=0;
	for(int i=0;i<num_threads;i++){
		start[i]=currentindex;
		int numbers_here=0;
		int endindex=min(lines,(i+1)*lines_to_each);
		if(i==(num_threads-1)) endindex=lines;
		for(int j=i*lines_to_each;j<endindex;j++){
			numbers_here+=numbers_each_line[j];
		}
		end[i]=currentindex+numbers_here-1;
		currentindex+=numbers_here;
	}
	//storing the start time
	struct timeval tp_start, tp_end;
    gettimeofday(&tp_start, NULL);
	//creating the threads
    pthread_t* threads=malloc(sizeof(pthread_t)*num_threads);
    for(long int i=0;i<num_threads;i++){
        pthread_t tid; 
        pthread_attr_t attr;
        pthread_attr_init(&attr); 
        struct data* d=malloc(sizeof(struct data));
        d->start=start[i];
        d->end=end[i];
        pthread_create(threads+i, &attr, runner2, d); 
    }
	//joining the threads
    for(long int i=0;i<num_threads;i++){
     int rj = pthread_join(threads[i],NULL);
     if (rj) {
        printf("ERROR; return code from pthread_join() is %d\n", rj);
        exit(-1);
     }
    }
	//setting the end time
	gettimeofday(&tp_end, NULL);
	int *finalarr=malloc(sizeof(int)*total_count);
	int curindex=0;
	//merging the arrays
	while(1){
		bool av=0;
		int minindex=-1;
		int minvalue=1e9;
		int which_thread=-1;
		for(int i=0;i<num_threads;i++){
			if(start[i]<=end[i]){
				//printf("%d %d\n",start[i],end[i]);
				av=1;
				if(newarr[start[i]]<minvalue){
					minvalue=newarr[start[i]];
					minindex=start[i];
					which_thread=i;
				}
			}
		}
		if(!av) break;
		start[which_thread]++;
		finalarr[curindex]=minvalue;
		curindex++;
	}
	//printing and outputting the results to file
	printf("Time : %ld microseconds\n", tp_end.tv_sec*1000000+tp_end.tv_usec - (tp_start.tv_sec*1000000+tp_start.tv_usec));
	close(STDOUT_FILENO);
	FILE *fp=fopen("output","w");
    // CHECKING IF FILE COULD BE OPENED SUCCESSFULLY
    if(fp==NULL){
      perror("File could not be opened");
      exit(1);
    }
	for(int i=0;i<total_count-1;i++) printf("%d ",finalarr[i]);
	printf("%d",finalarr[total_count-1]);
	fflush(stdout);
}
