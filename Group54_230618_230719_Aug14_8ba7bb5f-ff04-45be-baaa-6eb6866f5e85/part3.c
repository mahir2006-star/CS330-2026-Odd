#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <stdlib.h>
int main()
{
    int rc = fork();

    if (rc == 0) // child process
    {
        // closing the stdout stream so that a new file can get its file descriptor
        close(STDOUT_FILENO);
        // opening a file in write only mode(create if not exists) to flush the output to
        int fd=open("q3output.txt",O_CREAT|O_WRONLY,S_IRWXO|S_IRWXG|S_IRWXU);
        // checking if file has been opened correctly 
        if(fd==-1){
     	  printf("Can't open output file");
	  exit(1);
        }
        //printf("%d",fd);
        // printing text to the output file
        printf("Hello World. Can you see this? I am the child for q3\n");
        // flushing buffer contents to the file
        fsync(fd);
        //close(fd);
    }
    else if (rc > 0) // parent process
    {
        // waiting for child to terminate
        wait(NULL);
    }
    else 
    {
        // child couldnt be created
        printf("Error occurred during fork()\n");
    }
}
