#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

void calculate_sum(int a, int b, int id) {
	int total = a + b;
	printf("[Child Process %d] Math: %d + %d = %d\n", id, a, b, total);
}

int main() {
	pid_t pid1, pid2, pid3;
	printf("[Parent Process] Forking children to perform parallel calculations...\n\n");

	// Process 1
	pid1 = fork();
	if (pid1 == 0) {
		calculate_sum(100, 55, 1);
		return 0; // Child 1 terminates
	}
	// Process 2
	pid2 = fork();
	if (pid2 == 0) {
		calculate_sum(550, 250, 2);
		return 0; // Child 2 terminates
	}

	// Process 3
	pid3 = fork ();
	if (pid3 == 0) {
		calculate_sum(100, 200, 3);
		return 0; // child 3 terminates
	}


	// Parent waits for all three children to terminate
	wait (NULL) ;
	wait (NULL) ;
	wait (NULL);
	printf("\n[Parent Process] All children finished their work. Exiting. \n");
	return 0;
}
