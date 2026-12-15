#include <stdio.h>

int get_fixed_num(void) {
	return 42;
}
int main(void){
	int n = get_fixed_num();
	printf("Got: %d\n", n);
	return 0;
}

