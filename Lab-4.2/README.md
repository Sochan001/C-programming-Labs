# Mapping Process Runtime Topography Using Low-Level Hardware Debugging Infrastructure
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
## Task A
```bash
gcc -g target_mapping_heap_stack.c -o target_mapping_heap_stack
```

## Task B

```bash
gdb ./target_mapping_heap_stack
GNU gdb (Debian 17.2-1+b1) 17.2
Copyright (C) 2025 Free Software Foundation, Inc.
License GPLv3+: GNU GPL version 3 or later <http://gnu.org/licenses/gpl.htm>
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
Reading symbols from ./target_mapping_heap_stack...
```


## Task C
```bash
(gdb) break 20
Breakpoint 1 at 0x1204: file target_mapping_heap_stack.c, line 21.
(gdb) run
Starting program: /home/sochan/C-programming_lab/C-Labs/Lab-4.2/target_mapp>
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/usr/lib/x86_64-linux-gnu/libthread_db.so.>
Addresses:
BSS (Global): 0x555555558034
Stack (Local): 0x7fffffffdc84
Heap (Dynamic): 0x555555559010

Breakpoint 1, main () at target_mapping_heap_stack.c:21
21              printf("Ready for GDB inspection!\n");
```

## Task D
```bash
(gdb) info files
Symbols from "/home/sochan/C-programming_lab/C-Labs/Lab-4.2/target_mapping_heap_stack".
Native process:
        Using the running image of child process 556.
        While running this, GDB does not access memory from...
Local exec file:
        `/home/sochan/C-programming_lab/C-Labs/Lab-4.2/target_mapping_heap_stack', file type elf64-x86-64.
        Entry point: 0x555555555080
        0x0000555555554350 - 0x0000555555554374 is .note.gnu.build-id
        0x0000555555554374 - 0x0000555555554390 is .interp
        0x0000555555554390 - 0x00005555555543b4 is .gnu.hash
        0x00005555555543b8 - 0x00005555555544a8 is .dynsym
        0x00005555555544a8 - 0x0000555555554548 is .dynstr
        0x0000555555554548 - 0x000055555555455c is .gnu.version
        0x0000555555554560 - 0x0000555555554590 is .gnu.version_r
        0x0000555555554590 - 0x0000555555554650 is .rela.dyn
        0x0000555555554650 - 0x00005555555546b0 is .rela.plt
        0x0000555555555000 - 0x0000555555555017 is .init
        0x0000555555555020 - 0x0000555555555070 is .plt
        0x0000555555555070 - 0x0000555555555078 is .plt.got
        0x0000555555555080 - 0x0000555555555226 is .text
        0x0000555555555228 - 0x0000555555555231 is .fini
        0x0000555555556000 - 0x0000555555556062 is .rodata
        0x0000555555556064 - 0x0000555555556090 is .eh_frame_hdr
        0x0000555555556090 - 0x000055555555613c is .eh_frame
        0x0000555555556140 - 0x0000555555556160 is .note.gnu.property
        0x0000555555556160 - 0x0000555555556180 is .note.ABI-tag
        0x0000555555557dd0 - 0x0000555555557dd8 is .init_array
        0x0000555555557dd8 - 0x0000555555557de0 is .fini_array
        0x0000555555557de0 - 0x0000555555557fc0 is .dynamic
        0x0000555555557fc0 - 0x0000555555557fe8 is .got
        0x0000555555557fe8 - 0x0000555555558020 is .got.plt
        0x0000555555558020 - 0x0000555555558030 is .data
        0x0000555555558030 - 0x0000555555558038 is .bss
        0x00007ffff7fc6238 - 0x00007ffff7fc625c is .note.gnu.build-id in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7fc6260 - 0x00007ffff7fc6398 is .hash in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7fc6398 - 0x00007ffff7fc64f4 is .gnu.hash in /lib64/ld-li--Type <RET> for more, q to quit, c to continue without paging--c
nux-x86-64.so.2
        0x00007ffff7fc64f8 - 0x00007ffff7fc68a0 is .dynsym in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7fc68a0 - 0x00007ffff7fc6b51 is .dynstr in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7fc6b52 - 0x00007ffff7fc6ba0 is .gnu.version in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7fc6ba0 - 0x00007ffff7fc6c8c is .gnu.version_d in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7fc6c90 - 0x00007ffff7fc6ca8 is .rela.dyn in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7fc6ca8 - 0x00007ffff7fc6cd0 is .relr.dyn in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7fc7000 - 0x00007ffff7fef251 is .text in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7ff0000 - 0x00007ffff7ff66c0 is .rodata in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7ff66c0 - 0x00007ffff7ff66c1 is .stapsdt.base in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7ff66c4 - 0x00007ffff7ff7250 is .eh_frame_hdr in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7ff7250 - 0x00007ffff7ffaef0 is .eh_frame in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7ffb5a0 - 0x00007ffff7ffce60 is .data.rel.ro in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7ffce60 - 0x00007ffff7ffcfe0 is .dynamic in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7ffcfe0 - 0x00007ffff7ffd000 is .got in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7ffd000 - 0x00007ffff7ffd84c is .data in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7ffd860 - 0x00007ffff7ffe2e0 is .bss in /lib64/ld-linux-x86-64.so.2
        0x00007ffff7fc4120 - 0x00007ffff7fc4170 is .hash in system-supplied DSO at 0x7ffff7fc4000
        0x00007ffff7fc4170 - 0x00007ffff7fc41d4 is .gnu.hash in system-supplied DSO at 0x7ffff7fc4000
        0x00007ffff7fc41d8 - 0x00007ffff7fc4340 is .dynsym in system-supplied DSO at 0x7ffff7fc4000
        0x00007ffff7fc4340 - 0x00007ffff7fc43dc is .dynstr in system-supplied DSO at 0x7ffff7fc4000
        0x00007ffff7fc43dc - 0x00007ffff7fc43fa is .gnu.version in system-supplied DSO at 0x7ffff7fc4000
        0x00007ffff7fc4400 - 0x00007ffff7fc4438 is .gnu.version_d in system-supplied DSO at 0x7ffff7fc4000
        0x00007ffff7fc4438 - 0x00007ffff7fc4548 is .dynamic in system-supplied DSO at 0x7ffff7fc4000
        0x00007ffff7fc4550 - 0x00007ffff7fc4560 is .rodata in system-supplied DSO at 0x7ffff7fc4000
        0x00007ffff7fc4560 - 0x00007ffff7fc45b4 is .note in system-supplied DSO at 0x7ffff7fc4000
        0x00007ffff7fc45b4 - 0x00007ffff7fc4600 is .eh_frame_hdr in system-supplied DSO at 0x7ffff7fc4000
        0x00007ffff7fc4600 - 0x00007ffff7fc4748 is .eh_frame in system-supplied DSO at 0x7ffff7fc4000
        0x00007ffff7fc4750 - 0x00007ffff7fc53ec is .text in system-supplied DSO at 0x7ffff7fc4000
        0x00007ffff7fc53ec - 0x00007ffff7fc54a2 is .altinstructions in system-supplied DSO at 0x7ffff7fc4000
        0x00007ffff7fc54a2 - 0x00007ffff7fc54d6 is .altinstr_replacement in system-supplied DSO at 0x7ffff7fc4000
        0x00007ffff7db2388 - 0x00007ffff7db23ac is .note.gnu.build-id in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7db23b0 - 0x00007ffff7db6570 is .hash in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7db6570 - 0x00007ffff7dbb6c4 is .gnu.hash in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7dbb6c8 - 0x00007ffff7dce1c0 is .dynsym in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7dce1c0 - 0x00007ffff7dd6b88 is .dynstr in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7dd6b88 - 0x00007ffff7dd8472 is .gnu.version in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7dd8478 - 0x00007ffff7dd8ac8 is .gnu.version_d in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7dd8ac8 - 0x00007ffff7dd8b18 is .gnu.version_r in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7dd8b18 - 0x00007ffff7dd9340 is .rela.dyn in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7dd9340 - 0x00007ffff7dd98e0 is .rela.plt in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7dd98e0 - 0x00007ffff7dd99f8 is .relr.dyn in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7dda000 - 0x00007ffff7dda3d0 is .plt in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7dda3d0 - 0x00007ffff7dda3e0 is .plt.got in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7dda400 - 0x00007ffff7f416ed is .text in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f42000 - 0x00007ffff7f68020 is .rodata in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f68020 - 0x00007ffff7f68021 is .stapsdt.base in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f68040 - 0x00007ffff7f680a0 is rodata.cst32 in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f680a0 - 0x00007ffff7f680bc is .interp in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f680bc - 0x00007ffff7f6fb40 is .eh_frame_hdr in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f6fb40 - 0x00007ffff7f94688 is .eh_frame in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f94688 - 0x00007ffff7f94c88 is .gcc_except_table in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f94c88 - 0x00007ffff7f94ca8 is .note.gnu.property in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f94ca8 - 0x00007ffff7f94cc8 is .note.ABI-tag in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f95b98 - 0x00007ffff7f95bc8 is .tdata in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f95bc8 - 0x00007ffff7f95c18 is .tbss in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f95bc8 - 0x00007ffff7f95be0 is .init_array in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f95be0 - 0x00007ffff7f98940 is .data.rel.ro in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f98940 - 0x00007ffff7f98b80 is .dynamic in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f98b80 - 0x00007ffff7f98ff8 is .got in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f99000 - 0x00007ffff7f9a688 is .data in /usr/lib/x86_64-linux-gnu/libc.so.6
        0x00007ffff7f9a6a0 - 0x00007ffff7fa7d90 is .bss in /usr/lib/x86_64-linux-gnu/libc.so.6
```

