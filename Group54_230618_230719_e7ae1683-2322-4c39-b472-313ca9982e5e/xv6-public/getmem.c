#include "types.h"
#include "stat.h"
#include "user.h"
int main(int argc,char *argv[]){
	//1 ->stdout
	printf(1,"%d\n",memory());
    char *arr=malloc(sizeof(char)*20);
    printf(1,"%p\n",arr);
    int arrs[10];
    for(int i=0;i<10;i++){
        int rc=fork();
        if(rc==0) {
            while(1);
        }else{
            arrs[i]=rc;
        }
    }
    printf(1,"%d\n",childmemory());
    for(int i=0;i<10;i++) {kill(arrs[i]);}
    for(int i=0;i<10;i++) {wait();}
    free(arr);
	//Properly terminate
	exit();
}
