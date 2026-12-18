#include <stdio.h>

int main() {

	int matrix[2][3] = {
		{101,102,103},
		{201,202,203}
	};
	int val = matrix[1][1];
	printf("The value at matrix[1][1] is: %d\n", val);

	matrix[0][2] = 999;
	printf("The new value at matrix[0][2] is: %d\n", matrix[0][2]);
	return 0;

}

