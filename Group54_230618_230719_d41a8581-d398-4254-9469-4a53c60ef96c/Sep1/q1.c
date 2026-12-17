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
	if (argc != 3) {
		fprintf(stderr, "Usage: %s <file>\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	stream = fopen(argv[1], "r");
	if (stream == NULL) {
		perror("fopen");
		exit(EXIT_FAILURE);
	}
	int tq=strtonum(argv[2],0,strlen(argv[2]-1));
	char processname[100];
	int arrivaltime[100];
	int burstlength[100];
	int lineno=0;
	double turnaround;
	double waittime;
	waittime=0;
	turnaround=0;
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
		char proc=line[0];
		int startime=strtonum(line,2,secondblock-2);
		int burstlen=strtonum(line,secondblock,nread-1);
		processname[lineno]=proc;
		arrivaltime[lineno]=startime;
		turnaround-=startime;
		burstlength[lineno]=burstlen;
		//printf("%c %d %d\n",processname[lineno],arrivaltime[lineno],burstlength[lineno]);
		lineno++;
	}
	//printf("\n");
	free(line);
	fclose(stream);
	int runorder[1000];
	int arrtime[1000];
	int runtime[1000];
	for(int i=0;i<1000;i++){
	 runorder[i]=1001;
	 arrtime[i]=1001;
	 runtime[i]=1001;
	}
	int idx=0;
	int currentime=1;
	while(1){
	  int proctoschedule=-1;
	  int minarr=1e9;
	  for(int i=0;i<lineno;i++){
	   if (min(tq, burstlength[i]) > 0) minarr=min(minarr,arrivaltime[i]);
	  }
	  if(minarr==1e9) break;
	  if(currentime<minarr){
	     runorder[idx]=-1;
	     arrtime[idx]=currentime;
	     runtime[idx]=minarr-currentime;
	     currentime=minarr;
	     idx++;
	  }
	  for(int i=0;i<lineno;i++){
	      int duration=min(tq,burstlength[i]);
	      if(arrivaltime[i]==minarr && duration > 0){
	         runorder[idx]=i;
	         burstlength[i]-=duration;
	         runtime[idx]=duration;
	         arrtime[idx]=currentime;
	         arrivaltime[i]+=duration;
	         idx++;
	         currentime += duration; 
	         break; 
	      }
	  }
	}
	//for(int i=0;i<10;i++){
	// printf("%d %d %d\n",runorder[i],arrtime[i],runtime[i]);
	//}
	bool once = false;
	for(int i=0;i<lineno;i++){
	    int rc=fork();
	    if(rc==0){
	      int cut=1;
	      int j=0;
	      int totrun=0;
	      for(;j<1000;j++){
	         if(runorder[j]==1001) break;
	         if(runorder[j]==i){
	           if((arrtime[j]-cut)>0) {
	           printf("%c waiting\n",processname[i]);
	           sleep(arrtime[j]-cut);
	           cut=arrtime[j];
	           }
	           printf("%c running\n",processname[i]);
	           sleep(runtime[j]);
	           cut+=runtime[j];
	   	   totrun+=runtime[j];
	         }
	      }
	      exit(1);
	    }else{
	      // run
	      if (!once) {
	      once = true; 
	      int cut=1;
	      int j=0;
	      for(;j<1000;j++){
	         if(runorder[j]==-1){
	           if((arrtime[j]-cut)>0) {
	           sleep(arrtime[j]-cut);
	           cut=arrtime[j];
	           }
	           printf("Parent idle for %d\n",runtime[j]);
	           sleep(runtime[j]);
	           cut+=runtime[j];
	         }
	      }
	      }
	    }
	}
	for(int i=0;i<lineno;i++){
	wait(NULL);
	}
	waittime=turnaround-waittime;
	for(int i=0;i<1000;i++){
	 if(runorder[i]==1001 || runorder[i]==-1){
	 continue;
	 }
	 printf("%c ",processname[runorder[i]]);
	}
	printf("\n");
	double wt = 0, tr = 0;
	for (int i= 0; i < lineno; i++) {
	  double runstime=0,endtime=0;
	  double startime=0;
	  for(int j=0;j<1000;j++){
	    if(runorder[j]==i){
	    endtime=arrtime[j]+runtime[j];
	    runstime+=runtime[j];
	    if(startime==0) startime=arrtime[j];
	    }
	  }
	  tr+=endtime-startime;
	  wt+=endtime-startime-runstime;
	}
	printf("Average Turnaround Time : %f Average Wait Time:%f\n",((double)(tr))/lineno,((double)(wt))/lineno);
}
