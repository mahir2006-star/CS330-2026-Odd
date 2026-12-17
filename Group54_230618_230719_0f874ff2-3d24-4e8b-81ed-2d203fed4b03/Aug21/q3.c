#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#include <assert.h>
#include <string.h>
int main (int argc, char *argv[])
{
   // initializing two pipes for the overall execution
   int pipe1[2],pipe2[2];
   // creating first pipe
   int result1=pipe(pipe1);
   if(result1==-1){
        // printing error if pipe couldnt be made
   	printf("Error\n");
   	exit(1);
   }
   // creating pipe2
   int result2=pipe(pipe2);
   if(result2==-1){
   	// printing error if pipe couldnt be made
   	printf("Error\n");
   	exit(1);
   }
   // forking child1
   int rc=fork();
   if(rc>0){
    // closing write end of pipe1 to read succesfully
    close(pipe1[1]);
    // waiting for first child to write and terminate
    wait(NULL);
    // forking child 2 to run grep
    int rc2=fork();
    if(rc2==0){
        // duplicating read end of pipe1 into stdin
        dup2(pipe1[0],STDIN_FILENO);
        // duplicating write end of pipe2 into stdout
        dup2(pipe2[1],STDOUT_FILENO);
        // closing read end of pipe2
        close(pipe2[0]);
        // clsoing write end of pipe1
        close(pipe1[1]);
        // initializing myargs for child2
        char *myargs[3];
   	myargs[0]=strdup("grep");
   	// mapping to correct value from main function's arg
   	myargs[1]=argv[2];
   	// null termination
   	myargs[2]='\0';
   	// executing grep
   	execvp(myargs[0],myargs);
    }else{
    	// waiting for child2 to write and terminate
        wait(NULL);
        // duplicating read end of pipe2 to stdin
        dup2(pipe2[0],STDIN_FILENO);
        // closing write end of pipe2
        close(pipe2[1]);
        // initializing myargs for parent
        char *myargs[3];
   	myargs[0]=strdup("wc");
   	myargs[1]=strdup("-l");
   	// null termination
   	myargs[2]='\0';
   	// executing wc
   	execvp(myargs[0],myargs);
    }
   }else{
        // duplicating write end of pipe1 into stdout
   	dup2(pipe1[1],STDOUT_FILENO);
   	// closing read end of pipe 1
   	close(pipe1[0]);
   	// initializing myargs array for cat execution
   	char *myargs[3];
   	myargs[0]=strdup("cat");
   	//mapping to correct value from main function's arg
   	myargs[1]=argv[1];
   	myargs[2]='\0';
   	// executing cat
   	execvp(myargs[0],myargs);
   }
   return 0;
}

