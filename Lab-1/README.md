# **Decoding C program**
## Learning Objectives
By the end of this project, I will be able to:

* Explain how a `.c` source file is converted into an executable file
* Describe the four GCC stages (preprocessing, compilation, assembling and linking) and what each one does
* Run each stage separately with `gcc -E`, `-S` and `-c`, and identify the file it produces (`.i`, `.s`, `.o`)
* Inspect intermediate files with tools such as `objdump` to see the machine code inside an object file
* Explain what a symbol table and relocation entries are, and why an object file cannot run on its own
* Tell which stage causes which type of error (for example, a missing semicolon versus an undefined reference)
* Use the shortcut `gcc program.c -o program` and explain what it does behind the scenes

## GCC Compilation Stages

### 1. Preprocess

**Command:** <br>
``` gcc -E program.c -o program.i ```

In this stage, all the lines that starts with "#" is handled. It cannot understand C logic at all.

#### Purposes:
- Expands #include (In the  following program, #include <stdio.h>). The entire contents of the stdio.h header file replaces #include <stdio.h>
- Strips comments

### 2. Compilation 
**Command:** <br>
``` gcc -S program.i -o program.s ```

In this stage, the compiler can now actually understands and reads C. All the syntax error detection happens here.

#### Purposes:
- Parses the code and checks the syntax (If the  user missses a semicolon, error happens here.)
- Checks types (If the user assigns a string to an ```int```, the error occurs here.)
- Generates assembly for our specific CPU (the same C line ```return 0;``` is different for x86-64 and ARM64)

### 3. Assembling
**Command:** <br>
``` gcc -c program.s -o program.o  ``` <br>
Assembly is still text but the CPU needs actual bytes. Therefore, this stage translates each assembly line into its mahine code equivalent. <br>
The output **program.o** is an object file. so it cannot be seen by running ```cat```. <br>
We need to use a tool ```objdump``` to see the actual machine code. <br>
```objdump -d program.o```  <br>
An object file contains:
- Machine code
- Data like "Hello, WElcome to my World!" string
- A symbol table (lists every name thefile deals with and its status)
- Relocation entries

### 4. Linking 
**Command:** <br>
```gcc program.o -o program``` <br>
This stage does the final assembly.

#### Purpose
- Combines object files
- Resolves symbols
- Applies the relocations
- Adds Startup code (the program actually begins at _start, which will set things up and calls ```main```)
- Produces the final executable 

At last, running the executable file
```./program``` <br>

**Results:**
```
┌──(sochan㉿DESKTOP-A0CLPG0)-[~/project]
└─$ ./program
Hello, Welcome to my world!
```






    
