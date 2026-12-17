#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
int main(int argc,char *argv[]){
    // CHECKING IF PROGRAM RECEIVED CORRECT NUMBER OF ARGUMENTS
    if(argc!=4){
       perror("Incorrect number of arguments");
       exit(1);
    }
    // FETCHING REQUIRED DATA FROM COMMAND LINE ARGUMENTS
    int ln=atoi(argv[1]);
    int timeslice=atoi(argv[2]);
    FILE *fp=fopen(argv[3],"r");
    // CHECKING IF FILE COULD BE OPENED PROPERLY OR NOT
    if(fp==NULL){
      perror("File could not be opened");
      exit(1);
    }
    //CREATE DATA STRUCTURES TO HOLD CRUCIAL INFORMATION ABOUT PROCESSES
    char *line=NULL;
    ssize_t len=0;
    char processname[1000];
    int arrivaltime[1000];
    int burstlength[1000];
    int tickets[1000];
    int stridelen[1000];
    int curpass[1000];
    int next_time[1000];
    int offer[1000];
    int lineno=0;
    // PROCESSING THE FILE LINE BY LINE AND STORING INFORMATION PRESENT IN IT
    while(getline(&line,&len,fp)!=-1){
	char *token=strtok(line," \n");
	processname[lineno]=token[0];
	
	token=strtok(NULL," \n");
	arrivaltime[lineno]=atoi(token);
	next_time[lineno]=atoi(token);
	
	token=strtok(NULL," \n");
	burstlength[lineno]=atoi(token);
	
	token=strtok(NULL," \n");
	tickets[lineno]=atoi(token);
	stridelen[lineno]=ln/atoi(token);
	
	curpass[lineno]=0;
	offer[lineno]=0;
    	lineno++;
    }
    fclose(fp);
    // CREATING AND INITIALZING DATA STRUCTURES TO HOLD SCHEDULE AND RELATED INFORMATION
    int schedule[10000];
    int runtime[10000];
    int start_time[10000];
    for(int i=0;i<10000;i++){
       schedule[i]=-1;
       runtime[i]=-1;
       start_time[i]=-1;
    }
    // INITIALIZING CURRENT TIME TO 1
    int curtime=1;
    int idx=0;
    // PROCESSING PENDING PROCESSES ABD DETERMING SCHEDULE
    while(1){
      int nex_run_time=1e9;
      int index=-1;
      // CHECKING NEXT AVAILABLE RUN TIME OF ANY JOB AND ITS INDEX
      for(int i=0;i<lineno;i++){
         if(burstlength[i]==0) continue;
         nex_run_time=(nex_run_time>next_time[i])?next_time[i]:nex_run_time;
         if(next_time[i]<=curtime){
             if(offer[i]==0){
               int curmin=1e9;
               // IF JOB HAS ARRIVED NEWLY THEN SET ITS CURPASS TO MINM OF ALL OTHER EXISTING PROCESSES TO AVOID MONOPOLY AND STARVATION
               for(int j=0;j<lineno;j++){
                   if(burstlength[j]>0 && offer[j]==1) curmin=(curmin>curpass[j])?curpass[j]:curmin;
               }
               //SET CURPASS AND OFFER FOR FUTURE PROCESSING
               if(curmin!=1e9){
                 curpass[i]=curmin;
               }
               offer[i]=1;
             }
             // COMPARE INDEX WITH ALREADY EXISTING INDEX AND CHOOSE CORRECT JOB (THE ONE WITH MINIMUM CURPASS)
             if(index==-1) index=i;
             else if(curpass[index]>curpass[i]) index=i;   
         }
      }
      if(index==-1){
         //IF NO PROCESS SCHEDULED AND NO NEXT TIME AVAILABLE THEN BREAK OUT
         if(nex_run_time==1e9) break;
         //ELSE MOVE TO NEXT AVAILABLE RUN TIME
         curtime=nex_run_time;
      }else{
         // SCHEDULE JOB AT INDEX
         schedule[idx]=index;
         // COOMPUTE RUN TIME BASED ON TIME SLICE AVAILABLE AND BURST LENGTH
         int time_run=timeslice;
         if(burstlength[index]<time_run) time_run=burstlength[index];
         //SET APPROPRIATE VALUES FOR THE RUN
         runtime[idx]=time_run;
         start_time[idx]=curtime;
         //INCREMENT CURPASS WITH STRIDE
         curpass[index]+=stridelen[index];
         //DECREASE BURST LENGTH
         burstlength[index]-=time_run;
         // BURST IS STILL AVAILABLE UPDATE NEXT_TIME
         if(burstlength[index]>0) next_time[index]=curtime+time_run;
         //MOVE CURRENT TIME AND IDX
         curtime+=time_run;
         idx++;
      }
    }
    // PRINT THE SCHEDULE IN ORDER
    for(int i=0;i<idx;i++){
     printf("%c ",processname[schedule[i]]);
     fflush(stdout);
    }
    printf("\n");
    fflush(stdout);
    return 0;
}
