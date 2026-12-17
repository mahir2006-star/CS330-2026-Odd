#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#define ARRAY_SIZE 1000000

int main()
{
	int array[ARRAY_SIZE];
	int i, count=0;

	printf("\n\nProgram : 'memory'\n");
	printf("---------------------\n");

	printf ("\n\nPID : %d \n", getpid());	// TASK1: print the process ID
	printf( "Size of int : %ld \n", sizeof(int));  // TASK2: size of integer

	while (count++ < 10000) {

	for(i=0;i<ARRAY_SIZE/2;i++)
	{
		array[i] = 10;
	}

	for(i=1;i<ARRAY_SIZE/2;i++)
	{
		array[i] = array[i-1]+25;
	}

	}

	printf("\nPress Enter Key to exit.\n");

	getchar();
	return 0;
}

