#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#include <assert.h>

int main (int argc, char *argv[])
{
   // forking a child
   int rc=fork();
   if(rc<0){
        //printing error on  unsuccessfull fork
   	printf("Error in fork\n");
   }else if(rc==0){
        // count of arguments passed to main function
   	int count=argc;
   	// preparing myargs array to pass to execvp
   	char* myargs[count];
   	// mapping main function args to myargs
   	for(int i=1;i<count;i++){
   		myargs[i-1]=argv[i];
   	}
   	// terminating with a null character
   	myargs[count-1]='\0';
   	// running execvp to see the output
   	int return_val=execvp(myargs[0],myargs);
   	// returning faulty exit if execvp fails
   	if(return_val==-1){
   		exit(1);
   	}
   }else{
        // declaring variable to hold status of child
   	int status;
   	wait(&status);
   	// checking if child terminated without error and printing relevant messages
   	if((status)!=0){
   	printf("Command Failed to execute\n");
   	}else{
   	printf("Command Executed Successfully\n");
   	}
   }
   return 0;
}

