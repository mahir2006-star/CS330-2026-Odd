// From man page of getline
//
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include<math.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
// changing string argument to numerical form 
int strtonum(char* str,int start,int end){
    int num=0;
    for(int i=start;i<=end;i++){
        bool fine=0;
        // handling to check only valid characters have been used
        for(int j='0';j<='9';j++){
          if(str[i]==j){
             fine=1;
          }
        }
        if(fine==0) return -1;
    	num*=10;
    	num+=str[i]-'0';
    }
    return num;
}
int min(int x,int y){
 return (x>y)?y:x;
}
int main(int argc, char *argv[])
{
	FILE *stream;
	char *line = NULL;
	size_t size = 0;
	ssize_t nread;
	if (argc != 4) {
		fprintf(stderr, "Usage: %s <file>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	stream = fopen(argv[1], "r");
	if (stream == NULL) {
		perror("fopen");
		exit(EXIT_FAILURE);
	}
	int tq=strtonum(argv[2],0,strlen(argv[2]-1));
	int seed=strtonum(argv[3],0,strlen(argv[3])-1);
	srand(seed);
	char processname[100];
	int arrivaltime[100];
	int burstlength[100];
	int burster[100];
	int tickets[100];
	int lineno=0;
	int tot=0;
	int totaltime=0;
	while ((nread = getline(&line, &size, stream)) != -1) {
		//printf("Retrieved line of length %zd: %s\n", nread, line);
		int secondblock=-1;
		nread--;
		for(int i=2;i<nread;i++){
		 if(line[i]==' '){
		    secondblock=i+1;
		    break;
		 }
		}
		int thirdblock=-1;
		for(int i=secondblock;i<nread;i++){
		 if(line[i]==' '){
		    thirdblock=i+1;
		    break;
		 }
		}
		char proc=line[0];
		int startime=strtonum(line,2,secondblock-2);
		int burstlen=strtonum(line,secondblock,thirdblock-2);
		int ticketss=strtonum(line,thirdblock,nread-1);
		processname[lineno]=proc;
		arrivaltime[lineno]=startime;
		burstlength[lineno]=burstlen;
		burster[lineno]=burstlen;
		tickets[lineno]=ticketss;
		tot+=ticketss;
		//printf("%c %d %d\n",processname[lineno],arrivaltime[lineno],burstlength[lineno]);
		lineno++;
		totaltime+=burstlen;
	}
	//printf("Here");
	//printf("\n");
	free(line);
	fclose(stream);
	int runorder[1000];
	int arrtime[1000];
	int runtime[1000];
	int status[1000];
	for(int i=0;i<1000;i++){
	 runorder[i]=1001;
	 arrtime[i]=1001;
	 runtime[i]=1001;
	 status[i]=1;
	}
	int randnos[1000];
	int idx=0;
	while(1){
	 int cursum=0;
	 bool pos=0;
	 for(int i=0;i<lineno;i++)pos=pos|(status[i]==1);
	 if(!pos) break;
	 int randnumber=rand()%tot;
	 for(int i=0;i<lineno;i++){
	    if(status[i]==0) continue;
	    if(cursum>randnumber) break;
	    while(i<lineno){
	     if(status[i]==1) break;
	     i++;
	    }
	    int duration=min(tq,burstlength[i]);
	    if(duration>0){
	    	 randnos[idx]=randnumber;
	         runorder[idx]=i;
	         burstlength[i]-=duration;
	         idx++;
	         if(burstlength[i]==0) {
	         status[i]=0;
	         tot-=tickets[i];
	         }
	    }
	    cursum+=tickets[i];
	    }
	    if(!pos) break;
	 }
	for(int i=0;i<1000;i++){
	if(runorder[i]==1001) break;
	printf("%d ",randnos[i]);
	}
	printf("\n");
	for(int i=0;i<1000;i++){
	 if(runorder[i]==1001) break;
	 printf("%c ",processname[runorder[i]]);
	}
	printf("\n");
	for(int i=0;i<lineno;i++){
	 printf("%f ",(double)((double)(burster[i])/(double)totaltime));
	}
	printf("\n");
}
