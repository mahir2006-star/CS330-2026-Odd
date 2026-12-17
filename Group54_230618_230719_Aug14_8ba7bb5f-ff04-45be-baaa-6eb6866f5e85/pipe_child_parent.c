#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>
#define MAXBUFF 512

int main(int argc, char *argv[])
{
    // Setup our pipe
    char buff[MAXBUFF];
    int p[2];

    // Study the pipe system call - man pipe
    if (pipe(p) < 0)
      exit(1);

    int rc1 = fork();
    if (rc1 < 0) {
        // fork failed; exit
        fprintf(stderr, "fork #1 failed\n");
        exit(1);
    } 
    else if (rc1 == 0) {
     // Child #1
       // close the read end // This one only writes
       strcpy(buff, "hello from child\n");
       // writing to the write end of the pipe 
       write(p[1],buff,strlen(buff));  // complete
    } 
    else {
        // Parent process
        //waiting for the child process to complete so that we can read safely
        wait(NULL);
	char s[MAXBUFF];
	// Parent only reads - close the write end of the pipe
	close(p[1]);
        int i=read(p[0],s,MAXBUFF); // Read data sent over the pipe
        // placing end of line character to the buffer correctly
        s[i]='\0';
        printf("%s", s);        
	// add the missing line here 
	// closing the read end too
	close(p[0]);
       
    }

    return 0;
}
