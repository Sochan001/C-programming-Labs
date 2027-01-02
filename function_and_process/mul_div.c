#include <stdio.h>

int multiply(int a, int b){
	return a*b;
}
int divide(int a, int b){
	return a/b;
}

int main() {
	int multiple = multiply(5161, 16358);

	float div = divide(565210, 2222);
	printf("The mulplication is: %d\n", multiple);
	printf("the division is: %f\n", div);
	return 0;
}

