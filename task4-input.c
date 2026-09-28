#include <stdio.h>

int main(){
        char name[50];
        printf("enter your name:");
        //Read string from standard input
        scanf("%s",name);
        printf("Hello, %s! Welcome to OS class.\n", name);
        return 0;
}

