#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main () {
	printf("Main process\n");
	fork();
	wait(NULL);	
	printf("Child Process\n");
	return 0;
}

