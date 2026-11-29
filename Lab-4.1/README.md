# Auditing of Text and Initialized Data Segments via Hardware Disassembly 

In this lab, we wrote a target laboratory source code and set breakpoints and runtime popsitioning, mapped static text and data section bounds and audited initialized data memory layouts.

## Learning Objectives

By the end of this ba, I will be able to:
* disassemble compiled application subroutines into machine opcodes to track hardware instruction pointers.
* map static text and data section bounds
* inspect the memory layout address directly to determine raw data serialization representation

## Target Laboratory Source Code
```c
#include <stdio.h>
// 1. Data Selection (initialized global data)
int data_global_var = 0x12345678;
// 2. RoData Section (Read-Only string constant literal)
const char *text_string_literal = " Text_Segment_Verification";
// 3. Text Section (Function execution code block
void check_execution() {
        printf("Executing within the text segment instruction block.\n");
}
int main(){
        printf("Addresses:\n");
        printf("Data (Global Initialized): %p\n", (void*)&data_global_var);
        printf("Text String (ROData): %p\n", (void*)text_string_literal);
        printf("Text Code (Function): %p\n", (void*)&check_execution);
        check_execution();

// Breakpoint here to inspect text and data layers
        printf("Ready for Text/Data segment inspection!\n");
return 0;
}
```

### Task A:
In the first task, we compiled the source code inside the terminal using `-g` flag to preserve the structural naming and debugging metadata maps.
```bash
gcc -g target_mapping.c -o target_mapping
```

### Task B:
In the second task, we opened the program in a debugging tool, and set a stopping point (a breakpoint) so it pauses right after it loads, before it actually starts running.
```bash 
gdb ./target_mapping
GNU gdb (Debian 17.2-1+b1) 17.2
Copyright (C) 2025 Free Software Foundation, Inc.
License GPLv3+: GNU GPL version 3 or later <http://gnu.org/licenses/gpl.html>
This is free software: you are free to change and redistribute it.
There is NO WARRANTY, to the extent permitted by law.
Type "show copying" and "show warranty" for details.
This GDB was configured as "x86_64-linux-gnu".
Type "show configuration" for configuration details.
For bug reporting instructions, please see:
<https://www.gnu.org/software/gdb/bugs/>.
Find the GDB manual and other documentation resources online at:
    <http://www.gnu.org/software/gdb/documentation/>.

For help, type "help".
Type "apropos word" to search for commands related to "word"...
Reading symbols from ./target_mapping...
(gdb) break 17
Breakpoint 1 at 0x11d1: file target_mapping.c, line 18.
(gdb) run
Starting program: /home/sochan/C-programming_lab/C-Labs/Lab-4.1/target_mapping
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/usr/lib/x86_64-linux-gnu/libthread_db.so.1".
Addresses:
Data (Global Initialized): 0x555555558020
Text String (ROData): 0x555555556008
Text Code (Function): 0x555555555149
Executing within the text segment instruction block.

Breakpoint 1, main () at target_mapping.c:18
18              printf("Ready for Text/Data segment inspection!\n");
```

Based on the host library trace, the specific hardware architecture layout running this binary environment is `x86_64-linux-gnu`. 
The absolute runtime address pointer generated for the initialized global data variable is 0x555555558020. 

**Data segment vs Text segment**

- Text code (Function): 0x555555555149
- Data (Global Initialized): 0x555555558020

Here Text block sits lower than Data in the address layout.

Line 17 contains only a comment, which the compiler does not translate into any machine code, so no address exists in the debug line table for that line. GDB therefore moved the breakpoint forward to line 18, the next line that maps to a real instruction.
