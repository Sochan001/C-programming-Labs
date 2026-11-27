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

