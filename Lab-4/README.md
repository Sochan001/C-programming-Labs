# Data Types and OS Memory Management: A Practical Approach to Understanding System Internals
In this lab, we observed different data types sizes and variable addresses. We used `sizeof()` to observe how much memory each data type uses on our system. We learnt how the OS allocate physica or virtual memory to store the data. We observed where different variables live in memory and validate OS memory layout.

## Learning Objectives
By the end of this lab, I will be able to:
* know the data type sizes
* Print the address of each variable using `%p`
* Calculate the address difference between stack and heap

## Table 1
<br>
**Data type sizes across system architectures**

| Data Type | 16-bit | 32-bit | 64-bit | OS Impact |
| :--- | :---: | :---: | :---: | :--- |
| `char` | 1 byte | 1 byte | 1 byte | Consistent across architectures |
| `short` | 2 bytes | 2 bytes | 2 bytes | Memory-efficient counters |
| `int` | 2 bytes | 4 bytes | 4 bytes | Affects pointer arithmetic |
| `long` | 4 bytes | 4 bytes | 8 bytes | Critical for 64-bit addressing |
| `long long` | 8 bytes | 8 bytes | 8 bytes | Large file offsets |
| `float` | 4 bytes | 4 bytes | 4 bytes | IEEE 754 standard |
| `double` | 8 bytes | 8 bytes | 8 bytes | Precision calculations |
| `pointer` | 2 bytes | 4 bytes | 8 bytes | Address space limit |

## Task 1: Observing Data Type Sizes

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
We can observe that since the program is ran inside a 64-bit system architecture, the data sizes given of different datatypes are of 64-bit.

## Task 2: Observing Variable Addresses

We wrote a program that will provide the variable addresses using %p.

```c
#include <stdio.h>
#include <stdlib.h>

int global_var = 150;
int bss_var;

int main() {
        int local_var= 30;
        static int local_static = 20;
        int *heap_var = (int *)malloc(sizeof(int));
        *heap_var = 500;
        printf(".....Variable Addresses.....\n\n");
        printf("global_var: %p (Data/BSS)\n", (void*)&global_var);
        printf("bss_var: %p (Data/BSS)\n", (void*)&bss_var);
        printf("local_static: %p (Data/BSS)\n", (void*)&local_static);
        printf("heap_var ptr: %p (Stack - pointer)\n",(void*)heap_var);
        free(heap_var);
        return 0;
}
```
**Output**
```text
.....Variable Addresses.....

global_var: 0x65250fca9030 (Data/BSS)
bss_var: 0x65250fca903c (Data/BSS)
local_static: 0x65250fca9034 (Data/BSS)
heap_var ptr: 0x65252f274010 (Stack - pointer)
```

## Task 3: Pointer and Memory Allocation

In task 3, we wrote a program that prints the address of STACK and HEAP.

```c
#include <stdio.h>
#include <stdlib.h>

int main() {
        int *forheap;
        forheap = (int *)malloc(sizeof(int));
        *forheap = 30;
        printf("Address of pointer (STACK): %p\n", (void*)&forheap);
        printf("Address of data (HEAP): %p\n", (void*)forheap);
        printf("Value stored: %d\n", *forheap);
        return 0;
}
```
**Output**
```text
Address of pointer (STACK): 0x7ffe1f7847c8
Address of data (HEAP): 0x60b70a21f010
Value stored: 30
```

## Conclusion and Key takeaways
From this lab, we understood few concepts about datatypes and memory:
* Datatypes tell the OS how much memory to allocate and how to interpret it.
* Memory is segmented. For example, stack for locals, heap for dynamic, data/BSS for globals, text for code.
* The OS is responsible to manange all things like tracking, allocating, protecting, and virtualizing memory.
