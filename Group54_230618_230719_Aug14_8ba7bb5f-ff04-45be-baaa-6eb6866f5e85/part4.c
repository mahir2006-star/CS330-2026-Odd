#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>
int main()
{
  int pipefd[2];
  // checking if pipe could be formed
  if (pipe(pipefd) < 0) {
    perror("pipe");
    exit(1);
  }
  // forking a new process
  int rc=fork();
  // checking if child or parent
  if(rc==0){
   // duplicating pipefd[1] into STDOUT_FILENO
   dup2(pipefd[1],STDOUT_FILENO);
   // running ls through execvp
   char *myargs[2];
   myargs[0] = strdup("ls");      // program: "ls"
   myargs[1] = NULL;              // mark end of array
   execvp(myargs[0], myargs);     // runs ls
  }else{
   // waiting till child terminates
   wait(NULL); 
   // closing read end of file
   close(pipefd[1]);
   // duplicating read end of pipe into stdin
   dup2(pipefd[0],STDIN_FILENO);
   // running wc through 'system' system call
   system("wc -l");
  }
  return 0;
}
