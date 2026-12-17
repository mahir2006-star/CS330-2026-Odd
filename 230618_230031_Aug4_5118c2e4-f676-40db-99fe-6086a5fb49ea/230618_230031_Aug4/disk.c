#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

#define FNAME_SIZE 100
#define BLOCK_SIZE 16

int main(int argc, char *argv[])
{
  int n;
  FILE *fp;
  char dest_file_name[FNAME_SIZE];
  char buf[BLOCK_SIZE];
  bzero(dest_file_name, FNAME_SIZE);
  sprintf(dest_file_name, "vi.txt");
  fp = fopen(dest_file_name, "r");
  if (fp == NULL) {
	  perror("Can't open dest file");
	  exit(1);
  }
  while(1){
   bzero(buf,BLOCK_SIZE);
   n = (int)fread(buf, 1, BLOCK_SIZE, fp);
   if(n<BLOCK_SIZE) break;
  }
  fclose(fp);
}
