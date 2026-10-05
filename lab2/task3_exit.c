#include<stdio.h>
#include<unistd.h>

int main(){
	int num;
	printf("Enter a number (positive for success, negative for fail): ");
	scanf("%d", &num);
	if (num>0){
		printf("success\n");
		return 0;
	} 
	else {
		printf("Failure \n");
		return 1;
		 }
}

