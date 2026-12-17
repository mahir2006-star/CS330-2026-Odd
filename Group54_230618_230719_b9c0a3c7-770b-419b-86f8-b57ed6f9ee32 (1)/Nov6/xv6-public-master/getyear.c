#include "types.h"
#include "stat.h"
#include "user.h"
int main(int argc,char *argv[]){
	//1 ->stdout
	printf(1,"%d\n",get_year());
	//Properly terminate
	exit();
}
