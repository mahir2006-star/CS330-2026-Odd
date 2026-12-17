#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {

 printf("hello (pid:%d)\n", (int) getpid());
 // create child1
 int rc1 = fork();
 if (rc1 < 0) {
    // fork failed; exit
    fprintf(stderr, "fork failed\n");
    exit(1);
 } 
 // create child2
 int rc3=-1;
 if(rc1>0){
 int rc2 = fork();
 // update global variable rc3 for state check
 rc3=rc2;
 if (rc2 < 0) {
    // fork failed; exit
    fprintf(stderr, "fork failed\n");
    exit(1);
 } 
 }
 if (rc1 == 0) { // child (new process)
    printf("child (pid:%d)\n", (int) getpid());
    char *myargs[4];
    myargs[0] = strdup("wc");      // program: "wc"
    myargs[1] = strdup("fork_tree.c"); // arg: input file
    myargs[2] = strdup("-w");      // arg: word count
    myargs[3] = NULL;              // mark end of array
    execvp(myargs[0], myargs);     // runs word count
    printf("this shouldn’t print out");
 } else if(rc3==0){
    printf("child (pid:%d)\n", (int) getpid());
    char *myargs[4];
    myargs[0] = strdup("wc");      // program: "wc"
    myargs[1] = strdup("fork_tree.c"); // arg: input file
    myargs[2] = strdup("-m");      // arg: char count
    myargs[3] = NULL;              // mark end of array
    execvp(myargs[0], myargs);     // runs character count
    printf("this shouldn’t print out");
 }else{
    //make parent wait for the children to exit
    wait(NULL);wait(NULL);
 }
 return 0;

}
