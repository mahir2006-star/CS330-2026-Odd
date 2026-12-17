#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define FNAME_SIZE 100
#define BLOCK_SIZE 50000

int main(int argc, char *argv[])
{
  int n;
  int fp;
  char dest_file_name[FNAME_SIZE];
  char buf[BLOCK_SIZE];

  bzero(dest_file_name, FNAME_SIZE);
  sprintf(dest_file_name, "vi.txt");
  // changed to format used by open
  fp = open(dest_file_name, O_RDONLY);
  // check if error in file open
  if (fp == -1) {
	  perror("Can't open dest file");
	  exit(1);
  }

  bzero(buf,BLOCK_SIZE);
  // formatted according to read's syntax
  n = (int)read(fp,buf,BLOCK_SIZE);
  // printf("%s",buf);
  close(fp);
}
