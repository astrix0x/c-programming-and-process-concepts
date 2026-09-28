#include<stdio.h>
#include<unistd.h>

int main(){
	//gets current pid
	pid_t my_pid = getpid();

	//get parent pid
	pid_t my_ppid = getppid();

	printf("My PID is: %d\n", my_pid);
	printf("My Parend PID is: %d\n", my_ppid);

	printf("Sleeping for 20 seconds...\n");
	sleep(20);

	return 0;
}


