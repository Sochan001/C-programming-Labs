# Mapping Process Runtime Topography Using Low-Level Hardware Debugging Infrastructure

## Introduction

This lab investigates how a running C program uses different regions of memory, including the BSS segment, stack, and heap. A small C program was compiled with debugging symbols and examined using the GNU Debugger (GDB) and the `readelf` utility.

The main objective was to identify the memory addresses associated with a global uninitialized variable, a local stack variable, and dynamically allocated heap memory. The investigation also examined the executable's program headers, the process's runtime memory mappings, and selected memory contents through the Stack Pointer and a heap pointer. These steps provide a practical view of how program memory is arranged and accessed during execution.

## Target Laboratory Source Code

```c
#include <stdio.h>
#include <stdlib.h>

// 1. BSS Section (Uninitialized global data, defaults to 0)
int bss_global_var;

int main() {
        // 2. Stack Section (Local variables)
        int stack_local_var = 42;
        // 3. Heap Section (Dynamically allocated memory)
        int *heap_ptr = (int *)malloc(sizeof(int));
        if (heap_ptr == NULL) {
                return 1;
        }
        *heap_ptr = 99; // Assign value to heap memory
        printf("Addresses:\n");
        printf("BSS (Global): %p\n", (void*)&bss_global_var);
        printf("Stack (Local): %p\n", (void*)&stack_local_var);
        printf("Heap (Dynamic): %p\n", (void*)heap_ptr);
        // Breakpoint here to inspect memory
        printf("Ready for GDB inspection!\n");
        free(heap_ptr);
        return 0;
}
```

---

## Task A: Building with Debugging Symbols

For this task, the program was compiled from the terminal using GCC with the `-g` option. This option adds debugging information to the executable, such as source-level variable and line information. GDB can use this information to associate machine instructions with the original C source code and make it easier to inspect variables while the program is running.

The following command was used to compile the source file:

```bash
gcc -g target_mapping_heap_stack.c -o target_mapping_heap_stack
```

The command generated the executable file `target_mapping_heap_stack`, which was then used for debugging in the following tasks.

---

## Task B: Setting Boundaries and Runtime Positioning

In this task, the compiled program was opened in GDB and a breakpoint was set at line 20. The program was then started using the `run` command. The breakpoint caused execution to pause at the corresponding point in `main()`, before the program continued to the inspection message.

While the program was running, it printed the addresses of the global BSS variable, the local stack variable, and the dynamically allocated heap memory. The debugger output showed the following addresses:

| Memory Object | Address |
|---|---|
| BSS global variable (`bss_global_var`) | `0x555555558034` |
| Stack local variable (`stack_local_var`) | `0x7fffffffdc84` |
| Heap allocation (`heap_ptr`) | `0x555555559010` |

The GDB session also confirmed that the executable's debugging symbols were loaded and that the breakpoint was reached in `main()`.

### GDB Commands and Output

```gdb
(gdb) break 20
Breakpoint 1 at 0x1204: file target_mapping_heap_stack.c, line 21.

(gdb) run
Starting program: ./target_mapping_heap_stack

Addresses:
BSS (Global): 0x555555558034
Stack (Local): 0x7fffffffdc84
Heap (Dynamic): 0x555555559010

Breakpoint 1, main () at target_mapping_heap_stack.c:21
21              printf("Ready for GDB inspection!\n");
```

The addresses show that the three objects are located in different regions of the process's virtual address space. The global variable is in the program's BSS section, the local variable is stored in the stack frame, and the dynamically allocated integer is located in the heap.

---

## Task C: Mapping Static BSS Segment Bounds

In this task, the `info files` command was used in GDB to inspect the executable's sections and their address ranges. The output identified the `.data` section and the `.bss` section. In particular, the `.bss` section was shown to occupy the address range from `0x0000555555558030` to `0x0000555555558038`.

The address of the global variable was then checked directly using `print &bss_global_var`. GDB returned `0x555555558034`, which falls within the reported `.bss` section range. This confirms that `bss_global_var` is located in the BSS section.

### Relevant GDB Output

```gdb
(gdb) info files
0x0000555555558020 - 0x0000555555558030 is .data
0x0000555555558030 - 0x0000555555558038 is .bss

(gdb) print &bss_global_var
$1 = (int *) 0x555555558034 <bss_global_var>
```

### BSS Section Details

| Item | Address |
|---|---|
| BSS lower address | `0x0000555555558030` |
| BSS upper address | `0x0000555555558038` |
| Global variable address | `0x0000555555558034` |

The `readelf -l` command was also used to inspect the executable's ELF program headers and their section-to-segment mapping. The output identified the executable as a position-independent executable (PIE), with ELF file type `DYN`. It showed that the writable `LOAD` segment contains `.init_array`, `.fini_array`, `.dynamic`, `.got`, `.got.plt`, `.data`, and `.bss`.

The writable `LOAD` segment has a virtual address offset of `0x3dd0` and a memory size of `0x268` bytes. The BSS variable's offset within the executable's mapped image is `0x4034`. The runtime load base observed in GDB is `0x555555554000`. Adding the variable's offset to this base gives:

```text
Runtime load base:       0x555555554000
BSS variable offset:   + 0x000000004034
                         ----------------
Runtime variable address: 0x555555558034
```

This calculated address matches the address returned by GDB for `bss_global_var`. The comparison demonstrates how the executable's relative virtual address is relocated to its runtime address when the PIE is loaded into memory.

---

## Task D: Extracting OS Kernel Address Tables

To examine the active virtual memory mappings of the running process, the `info proc mappings` command was executed in GDB. This command displays the virtual memory regions allocated to the process, including their starting and ending addresses, sizes, access permissions, and associated mapping labels.

From the mapping table, the dedicated memory regions labeled `[heap]` and `[stack]` were identified. The heap mapping was found to range from `0x0000555555559000` to `0x000055555557a000`, with a total size of `0x21000` bytes. The stack mapping was found to range from `0x00007ffffffde000` to `0x00007ffffffff000`, with a total size of `0x21000` bytes.

### Memory Mapping Results

| Memory Region | Lower Address | Upper Address | Size |
|---|---|---|---|
| Heap | `0x0000555555559000` | `0x000055555557a000` | `0x21000` |
| Stack | `0x00007ffffffde000` | `0x00007ffffffff000` | `0x21000` |

The mapping results demonstrate that the heap and stack occupy distinct regions within the process's virtual address space. The heap is located in the lower virtual address region, while the stack is mapped near the upper end of the process's address space. These mappings provide an overview of how the operating system organizes memory for dynamic allocation and stack-based operations.

---

## Task E: Auditing Local Register States and Low-Level Cells

To investigate the local stack workspace, the variable `stack_local_var` was examined using GDB. The command `print stack_local_var` returned a value of `42`, while `print &stack_local_var` revealed that the variable was stored at the memory address `0x7fffffffdc84`.

The command `x/4wx $sp` was then used to examine four consecutive 32-bit words starting from the address held in the Stack Pointer register. The output revealed the following raw memory contents:

### Stack Workspace Inspection

| Memory Address | Raw Value |
|---|---|
| `0x7fffffffdc80` | `0x00000000` |
| `0x7fffffffdc84` | `0x0000002a` |
| `0x7fffffffdc88` | `0x55559010` |
| `0x7fffffffdc8c` | `0x00005555` |

The value `0x0000002a` corresponds to the decimal value `42`, confirming that the local variable `stack_local_var` appears in the inspected stack memory. Its address, `0x7fffffffdc84`, is four bytes after the starting address displayed by the Stack Pointer inspection, which is consistent with the second 32-bit word in the examined memory sequence.

### Heap Data Pool Inspection

The heap pointer was examined to determine the address and contents of the dynamically allocated memory. The command `print heap_ptr` returned the address `0x555555559010`, while `x/1wd heap_ptr` revealed the decimal value `99` stored at that memory location.

| Command | Result |
|---|---|
| `print heap_ptr` | `0x555555559010` |
| `x/1wd heap_ptr` | `99` |

This confirms that the heap pointer references a memory location containing the value `99`. The result demonstrates how a pointer can be used to access data stored in dynamically allocated memory within the heap region.

### Program Continuation and Cleanup

After completing the memory inspection, the `continue` command was issued to resume the program's execution. The program displayed the message `Ready for GDB inspection!` and subsequently exited normally. Finally, the `quit` command was used to close the GDB session, completing the debugging and memory inspection process.

---

## Conclusion

This lab demonstrated how a C program's memory layout can be investigated using GCC, GDB, and `readelf`. The program was compiled with debugging symbols, executed under GDB, and inspected to identify the locations of its global, local, and dynamically allocated variables.

The investigation confirmed that `bss_global_var` was located within the `.bss` section at `0x555555558034`, `stack_local_var` was stored at `0x7fffffffdc84` with the value `42`, and `heap_ptr` referenced the heap address `0x555555559010`, where the value `99` was stored. The process memory map also provided the lower and upper address boundaries of the heap and stack regions. Finally, inspecting memory through the Stack Pointer and the heap pointer provided a direct view of the raw values stored at those addresses.

Overall, the tasks provided practical experience with executable debugging information, ELF program headers, runtime virtual memory mappings, and direct memory inspection. They illustrated the different roles of the BSS, stack, and heap regions and how debugging tools can be used to examine a program's memory while it is running.
