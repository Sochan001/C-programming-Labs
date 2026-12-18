#include <stdio.h>

struct student {
	int id;
	char grade;
};
int main() {
	// create and initialilze an instance of our struct
	struct student s1 = {101, 'A'};
	// read and write operations 
	printf("== Student s1 Details==");
	printf("ID: %d\n", s1.id);
	printf("Grade: %c\n", s1.grade);

	// memory architecture proof
	printf("Size of int id: %lu bytes \n", sizeof(s1.id));
	printf("Size of char grade: %lu byte \n", sizeof(s1.grade));

	//sum of variables = 4 + 1 + 3 = 8 bytes. 3 bytes is structure padding
	printf("Total struct size: %lu bytes\n", sizeof(s1));
	
	return 0;
}

