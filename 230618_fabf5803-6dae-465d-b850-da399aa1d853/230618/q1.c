#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
// COMPARATOR AS GIVEN IN QUESTION
static int cmp(const void*p1,const void*p2){
	if(*(const int *)p1>*(const int*)p2) return 1;
	if(*(const int *)p1<*(const int*)p2) return -1;
	return 0;
}
// NUMBER TO STRING CONVERTER
char *numtostr(int num){
     int len=0;
     int orignum=num;
     // COUNTING STRLENGTH OF NUMBER 
     while(num){
      num/=10;
      len++;
     }
     char *result=malloc((len+1)*sizeof(char));
     // PUSHING TO AN ARRAY
     result[len]='\0';
     while(orignum){
       int chars=orignum%10;
       result[len-1]=chars+'0';
       orignum/=10;
       len--;
     }
     return result;
}
int main(int argc,char *argv[]){
    // CHECKING IF CORRECT NO OF ARGUMENTS ARE PASSED OR NOT
    if(argc!=4){
       perror("Incorrect number of arguments");
       exit(1);
    }
    // FETCHING REQUIRED DATA FROM COMMAND LINE ARGUMENTS
    int num_children=atoi(argv[1]);
    int num_lines=atoi(argv[3]);
    FILE *fp=fopen(argv[2],"r");
    // CHECKING IF FILE COULD BE OPENED SUCCESSFULLY
    if(fp==NULL){
      perror("File could not be opened");
      exit(1);
    }
    char *line=NULL;
    ssize_t len=0;
    // MAINTAINING A 2D ARRAY TO STORE LINES
    char **lines=malloc(sizeof(char*)*num_lines);
    int lineno=0;
    // STORING LINES FROM THE FILE
    while(getline(&line,&len,fp)!=-1){
        lines[lineno]=strdup(line);
    	lineno++;
    }
    fclose(fp);
    // FORKING CHILD PROCESSES TO CARRY OUT NECESSARY TASKS
    for(int i=0;i<num_children;i++){
        int rc=fork();
        // CHECKING IF CHILD COULD BE FORKED SUCCESSFULLY
        if(rc<0){
         perror("Error forking child");
         exit(1);
        }
        if(rc==0){
                // CONVERTING CHILDS PID INTO A STRING
                int pids=getpid();
                char *fn=strdup(numtostr(pids));
                // CLOSING STDOUT AND CHECKING FOR SUCCESSFUL CLOSE
                int closure=close(STDOUT_FILENO);
                if(closure==-1){
                 perror("STDOUT could not be closed");
                 exit(1);
                }
                // OPENING THE NEW FILE CREATING IF NOT EXISTS WITH PROPER PERMISSIONS
                int fd=open(fn,O_CREAT|O_WRONLY|O_APPEND,S_IRWXU|S_IRWXG|S_IRWXO);
                // CHECKING IF ANY ERROR OCCURED
                if(fd==-1){
                 perror("FILE ISSUE");
                 exit(1);
                }
                //GOING LINE BY LINE FROM THE ITH LINE ONWARDS AT JUMPS OF NUM_CHILDREN
    		for(int j=i;j<num_lines;j+=num_children){
    		        // FETCHING LINE NUMBER J
    			char *tokenizedline=strdup(lines[j]);
    			int numbers[1028];
    			// GOOD PRACTICE TO INITIALIZE
    			for(int m=0;m<1028;m++) numbers[m]=1e9;
    			// TOKENIZING THE LINE AND STORING THE NUMBERS 
    			int k=0;
    			char *token=strtok(tokenizedline," \n");
    			for(int l=0;token!=NULL;l++){
    			     k++;
    			     numbers[l]=atoi(token);
    			     token=strtok(NULL," \n");
    			}
    			//SORTING THE NUMBERS AS STATED IN QUESTION
    			qsort(numbers,k,sizeof(int),cmp);
    			//PRINTING SORTED RESULT TO FILE PID
    			for(int l=0;l<k;l++){
    			 printf("%d ",numbers[l]);
    			 fflush(stdout);
    			}
    			printf("\n");
    			fflush(stdout);
    		}
    		// CLOSING THE OPEN FILE DESCRIPTOR
    		close(fd);
    		//MAKING THE CHILD EXIT TO PREVENT INCORRECT SPAWNING
    		exit(1);
    	}
    }
    // WAITING TO REAP CHILDREN POST COMPLETION
    for(int i=0;i<num_children;i++){
    	wait(NULL);
    }
    return 0;
}
