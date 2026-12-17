#include<string.h>
#include<stdlib.h>
#include<stdio.h>
int main(){
    char *str=malloc(sizeof(char)*100);
    int result=sprintf(str,"%d",10);
    printf("%d %s\n",result,str);
}