#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>
#define SIZE 512

int
main(int argc, char *argv[])
{
    // Setup our pipe
    char buff[SIZE];
    int p[2];

    if (pipe(p) < 0)
      exit(1);

    int rc1 = fork();
    if (rc1 < 0) {
        fprintf(stderr, "fork #1 failed\n");
        exit(1);
    } else if (rc1 == 0) {
       close(p[0]);   			// Child only writes
       int a = atoi(argv[1]), b = atoi(argv[2]);
       if (a > b) 
          strcpy(buff, argv[1]);
       else 
          strcpy(buff, argv[2]);
       write(p[1], buff, 512);
    } else {
        // Parent process
	  close(p[1]); 		 	// Parent only reads
          read(p[0], buff, 512); 	// Read in from p[0]
          printf("%s\n", buff);           // Print out buffer
          int wc = waitpid(rc1, NULL, 0);
    }
    return 0;
}
