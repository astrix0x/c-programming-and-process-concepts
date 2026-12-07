#include<stdio.h>
#include<unistd.h>
int main(){
	fork();
	printf("This is fork 1 \n");
	fork();
	printf("This is fork 2 \n");
	return 0;
}
