#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

#define FNAME_SIZE 100
#define BLOCK_SIZE 256

int main(int argc, char *argv[])
{
  int n;
  FILE *fp;
  char dest_file_name[FNAME_SIZE];
  char buf[BLOCK_SIZE];

  bzero(dest_file_name, FNAME_SIZE);
  sprintf(dest_file_name, "vi.txt");

  fp = fopen(dest_file_name, "r");
  // using fileno to get file number through file pointer
  int fd= fileno(fp);
  // checking if file was opened successfully for reading
  if (fd == -1) {
	  perror("Can't open dest file");
	  exit(1);
  }
 
  bzero(buf,BLOCK_SIZE);
  // using read instead of fread
  n = read(fd, buf, BLOCK_SIZE);
  puts (buf);
  // using close on fd instead of fclose on fp
  close(fd);
}
