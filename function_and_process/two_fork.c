#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){
	printf(" Before fork, PID: %d\n", getpid());
	fork();
	printf(" after first fork, PID: %d\n", getpid());
	fork();
	printf(" after second fork, PID: %d\n", getpid());
	return 0;
}

