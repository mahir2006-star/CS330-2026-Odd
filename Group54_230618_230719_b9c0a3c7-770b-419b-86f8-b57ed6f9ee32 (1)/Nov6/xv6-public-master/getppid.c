#include "types.h"
#include "stat.h"
#include "user.h"
int main(int argc,char *argv[]){
	//1 ->stdout
    printf(1,"Process's pid : %d\n",getpid());
    int rc=fork();
    if(rc==0){
        printf(1,"From Child : Parent's pid : %d\n",get_ppid());
    }
    if(rc!=0) wait();
	//Properly terminate
	exit();
}
