#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#include <assert.h>
#include<string.h>
int main (int argc, char *argv[])
{
   // finding sizes of the two programs to be executed
   int size1=0;
   int size2=0;
   // running a loop to retrieve size of arguments for first program
   for(int i=0;i<strlen(argv[1]);i++){
    size1=size1*10;
    size1+=argv[1][i]-'0';
   }
   // running a loop to retrieve size of arguments of second program
   for(int i=0;i<strlen(argv[2]);i++){
    size2=size2*10;
    size2+=argv[2][i]-'0';
   }
   // forking a child
   int rc=fork();
   if(rc<0){
   	// printing error if child could not be forked
   	printf("Error in child 1\n");
   }else if(rc==0){
        // printing hello from child1
        printf("I am Child 1 %d\n",getpid());
        // initializing new agrs for first child
   	char* myargs[size1+1];
   	// mapping myargs to appropriate arguments of main function
   	for(int i=3;i<3+size1;i++){
   		myargs[i-3]=argv[i];
   	}
   	// termianting with a null
   	myargs[size1]='\0';
   	// checking if things executed succesfully
   	int return_val=execvp(myargs[0],myargs);
   	if(return_val==-1){
   		exit(1);
   	}
   }else{
        // declaring variable to hold return status of child
   	int status;
   	wait(&status);
   	// processing further based on whether child executed properly
   	if((status)!=0){
   	printf("Command Failed to execute\n");
   	}
   	// forking a second child
   	int rc2=fork();
   	if(rc2<0){
   	 // printing an error message if child2 couldnt be forked
   	 printf("Error in child2\n");
   	}else if(rc2>0){
   	 // declaring variable to hold return status of child
   	 int status2;
   	 wait(&status2);
   	 // processing further based on whether child executed properly
   	 if((status2)!=0){
   	  printf("Command Failed to execute\n");
   	 }
   	 printf("I am parent %d\n",getpid());
  	}else{
  	  // printing hello from child2
  	  printf("I am Child 2 %d\n",getpid());
  	  // initializing new agrs for second child
   	  char* myargs[size2+1];
   	  // mapping myargs to appropriate arguments of main function
   	  for(int i=3+size1;i<3+size1+size2;i++){
   		myargs[i-3-size1]=argv[i];
   	  }
   	  // termianting with a null
   	  myargs[size2]='\0';
   	  int return_val=execvp(myargs[0],myargs);
   	  // checking if things executed succesfully
   	  if(return_val==-1){
   		exit(1);
   	  }
  	}
   }
   return 0;
}

