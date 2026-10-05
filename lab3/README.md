# Lab 3: Investigating Process Lifecycles and OS Interaction

This lab is about how C programs talk to the Linux kernel — checking process identity, controlling execution time, and telling the OS shell if it succeeded or failed. 5 small tasks.

## File Structure

```
lab3/
├── Screenshots/
│   ├── task1_monitor.png
│   ├── task2_pid_ppid.png
│   ├── task3_osError_check.png
│   ├── task4.png
│   └── task5_controlFlow.png
├── task1_alive.c
├── task1
├── task2_identify.c
├── task2
├── task3_exit.c
├── task3
├── task4_input.c
├── task4
├── task5_control.c
└── task5
```

## Task 1: The Long-Running Process

**Source (task1_alive.c):**
```c
#include<stdio.h>
#include<unistd.h>
int main(){
	printf("I am starting..\n");
	for(int i=1;1<=30;i++){
		sleep(1);
	}
	printf("I am finished.\n");
	return 0;
}
```

![Task 1](Screenshots/task1_monitor.png)

Compiled with `gcc task1_alive.c -o task1` and ran it in background with `./task1 &`, so terminal stays free to run other commands. `ps aux | grep task1` shows the process still alive (state `S` = sleeping) across multiple checks.

Side note: the loop condition is `1<=30` instead of `i<=30`, so it never really counts up properly and just loops forever instead of stopping after 30 sec — that's why `ps aux` keeps finding it alive even after a while.

## Task 2: Process Identity (PID and PPID)

**Source (task2_identify.c):**
```c
#include<stdio.h>
#include<unistd.h>

int main(){
	pid_t my_pid = getpid();
	pid_t my_ppid = getppid();

	printf("My PID is: %d\n", my_pid);
	printf("My Parend PID is: %d\n", my_ppid);

	printf("Sleeping for 20 seconds...\n");
	sleep(20);

	return 0;
}
```

![Task 2](Screenshots/task2_pid_ppid.png)

`getpid()` and `getppid()` give us the process's own ID and its parent's ID. Ran with `./task2 &`, got `My PID is: 50439`. Then checked with `ps -p 50439 -o pid,ppid,cmd` and it showed same PID `50439` with PPID `33060` (which is the shell) — so it matches what the OS actually has.

## Task 3: Exit Codes and OS Feedback

**Source (task3_exit.c):**
```c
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
```

![Task 3](Screenshots/task3_osError_check.png)

Every program returns an int exit code to the OS when it's done, 0 = success, non-zero = fail. Shell keeps it in `$?`. Entered `10` → printed `success`, `echo $?` gave `0`. Entered `-10` → printed `Failure`, `echo $?` gave `1`. So the `return` value in main() is literally what the shell reads.

## Task 4: Standard I/O Streams

**Source (task4_input.c):**
```c
#include<stdio.h>

int main(){
	char name[50];
	printf("Enter your name: ");
	scanf("%s", name);
	printf("Hello, %s! Welcome to the OS Class. \n", name);
	return 0;
}
```

![Task 4](Screenshots/task4.png)

`scanf()` reads from stdin, `printf()` writes to stdout — the two default streams OS gives every process. Typed "Frosty" and it got printed back correctly in the greeting.

## Task 5: Conditional Execution and Termination

**Source (task5_control.c):**
```c
#include<stdio.h>
#include<unistd.h>

int main(){
	int choice;

	printf("Current PID: %d\n", getpid);

	printf("Do you want to continue? (1 for yes, 0 for No): ");
	scanf("%d",&choice);

	if (choice==1){
		printf("Continuing..\n");
		sleep(5);
		return 0;
	}
	else {
		printf("Exiting..\n");
		return 1;
	}
}
```

![Task 5](Screenshots/task5_controlFlow.png)

Program branches based on what user picks, then returns diff exit code depending on that. Picked `1` → `Continuing..` and `echo $?` gave `0`. Picked `0` → `Exiting..` and `echo $?` gave `1`.

Side note: `getpid` is used without the `()`, so printf just prints the function's memory address as if it was an int instead of actually calling it — that's why "Current PID" shows some random big negative number instead of a normal PID in the screenshot.

## Conclusion

All 5 tasks basically show that a running program is more than just text on screen — it's got its own PID/PPID from the kernel, can be watched live with `ps`, talks through stdin/stdout, and tells the OS if it worked or not through the exit code ($?).
