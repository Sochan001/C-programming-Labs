# Data Types and OS Memory Management: A Practical Approach to Understanding System Internals
In this lab, we observed different data types sizes and variable addresses. We used `sizeof()` to observe how much memory each data type uses on our system. We learnt how the OS allocate physica or virtual memory to store the data. We observed where different variables live in memory and validate OS memory layout.

## Learning Objectives
By the end of this lab, I will be able to:
* know the data type sizes
* Print the address of each variable using `%p`
* Calculate the address difference between stack and heap

## Task 1 : : Observing Data Type Sizes

We wrote a program that reads process information using `sizeof()`.

```c
#include <stdio.h>
int main() {
        printf("=== Data Type Sizes on This System ===\n");

        printf("char: %zu bytes\n", sizeof(char));
        printf("int: %zu bytes\n", sizeof(int));
        printf("float: %zu bytes\n", sizeof(float));
        printf("double: %zu bytes\n", sizeof(double));
        printf("long: %zu bytes\n", sizeof(long));
        printf("pointer: %zu bytes\n", sizeof(int*));
        return 0;
}
```

We saved this as `datatype_size.c` and compiled it with the default settigns:

```bash
gcc datatype_size.c -o datatype_size
./datatype_size
```

**Output**
```text
=== Data Type Sizes on This System ===
char: 1 bytes
int: 4 bytes
float: 4 bytes
double: 8 bytes
long: 8 bytes
pointer: 8 bytes
```

## Task 2: Observing Variable Addresses

