# Classification of C Functions by Arguments and Return Values

## Type 1: Without argument and without return value
```
#include <stdio.h>

void print_smth(void) {
        printf("No arguments and No return!\n");
}

int main(void) {
        print_smth();
        return 0;
}
```
In those tasks where an action does not require input or produce out data, we use without arguments and without return value programs. In type 1, there are no arguments and it does not return any value.
```
gcc without_arg_without_return.c -o without_arg_without_return
```
After compiling the program, we get the result:
```
./without_arg_without_return
No arguments and No return!
```

## Type 2: Without arguments but with return value
```
#include <stdio.h>

int get_fixed_num(void) {
        return 42;
}

int main(void){
        int n = get_fixed_num();
        printf("Got: %d\n", n);
        return 0;
}
```
This type of program is used to fetch and generate data without external input. In type 2, no arguments are used but a value is returned in line 4.
```
gcc without_arg_with_return.c -o without_arg_with_return
```
After compiling the program, we get the result:
```
./without_arg_with_return
Got: 42
```

## Type 3: With arguments and No return value

```
#include <stdio.h>

void print_sum(int a, int b){
        printf("sum is: %d\n", a + b);
}

int main(void) {
        print_sum(5,3);
        return 0;
}
```
This type of program is used to process external input and perform side effects such as printing without returning data. In type 3, an argument is given in line 3 but no value is returned.
```
gcc with_arg_no_return.c -o with_arg_no_return
```
After compiling the program, we get the result:
```
./with_arg_no_return
sum is: 8
```

## Type 4: With Arguments and With return value

```
#include <stdio.h>

int add(int a, int b){
        return a+b;
}
int main(){
        int result= add(5,3);
        printf("Result: %d\n", result);
        return 0;
}
```
In this program, it accepts input, processes it and returns a result. In type 4, arguments are used in line 3 and 7 and a value is returned in line 4.
```
 gcc with_arg_with_return.c -o with_arg_with_return
```
After compiling the program, we get the result:
```
./with_arg_with_return
Result: 8
```
