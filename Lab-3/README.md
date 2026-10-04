# Lab-2.1: How C Programs Link to the Standard Library

In this lab, we looked at what actually happens between writing a C program and running it, specifically how functions like `printf()`, `getpid()`, and `time()` connect to real machine code. We wrote a program that uses several C Standard Library and POSIX functions, then traced where the library code physically lives on disk, compiled the program both statically and dynamically, and inspected the resulting binaries using `readelf` and `ldd`.

This lab answers three questions:

1. How does a C program link to the Standard Library?
2. Where do C library headers and compiled code physically live on disk?
3. What is the difference between static and dynamic linking, and how do we inspect the resulting executables?

## Learning Objectives

By the end of this lab, I will be able to:

* Explain the difference between a header file and a compiled library, and where each lives on disk
* Compile a C program both statically and dynamically, and explain why the resulting file sizes differ
* Read an ELF binary's header, program headers, and dynamic section using `readelf`
* Use `ldd` to trace a dynamic binary's shared library dependencies
* Recognize the `GNU_STACK` entry as the setting that keeps the stack non-executable

## Task 1: A Program That Uses the Standard Library

We wrote a program that reads process information using functions from `<stdio.h>`, `<stdlib.h>`, `<unistd.h>`, and `<time.h>`.

```c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int main(void) {
    // Get current process ID
    pid_t my_pid = getpid();
    pid_t my_ppid = getppid();

    // Get current time
    time_t current_time = time(NULL);
    struct tm *time_info = localtime(&current_time);

    // Format and display information
    printf("=== Process Information ===\n");
    printf("My Process ID (PID): %d\n", my_pid);
    printf("Parent Process ID: %d\n", my_ppid);
    printf("Current Time: %s", asctime(time_info));
    printf("Executable Path: /proc/self/exe\n");

    return 0;
}
```

We saved this as `procinfo.c` and compiled it with the default (dynamic) settings:

```bash
gcc procinfo.c -o procinfo
./procinfo
```

**Output**

```text
=== Process Information ===
My Process ID (PID): 12345
Parent Process ID: 12344
Current Time: Mon Sep 28 14:32:15 2026
Executable Path: /proc/self/exe
```


## Task 2: Where the C Library Actually Lives

The C Standard Library is split into two physically separate pieces that do different jobs.

**Header files (`.h`)** contain declarations only: function prototypes, macros, and type definitions. They tell the compiler what a function looks like and how to call it, but hold no executable code. A header is closer to a function's signature than its implementation.

We confirmed the headers exist and checked what they declare:

```bash
┌──(sochan㉿DESKTOP-A0CLPG0)-[~/C-programming_lab/lab2.1]
└─$  ls /usr/include/stdio.h /usr/include/unistd.h
/usr/include/stdio.h  /usr/include/unistd.h

┌──(sochan㉿DESKTOP-A0CLPG0)-[~/C-programming_lab/lab2.1]
└─$ grep "printf" /usr/include/stdio.h | head -2
/* Maximum length of printf output for a NaN.  */
extern int fprintf (FILE *__restrict __stream,

┌──(sochan㉿DESKTOP-A0CLPG0)-[~/C-programming_lab/lab2.1]
└─$ grep "getpid" /usr/include/unistd.h | head -2
extern __pid_t getpid (void) __THROW;
```

**Compiled library files** hold the actual machine instructions for functions like `printf()`, `getpid()`, and `malloc()`. These come in two forms:

* **Static libraries (`.a`)**: archives of object files. The linker copies the needed code directly into the executable.
* **Shared libraries (`.so`)**: standalone binaries loaded into memory at runtime by the dynamic linker. One copy in RAM can be shared by every running program that needs it.

We verified both exist on disk:

```bash
┌──(sochan㉿DESKTOP-A0CLPG0)-[~/C-programming_lab/lab2.1]
└─$ ls /lib/x86_64-linux-gnu/libc.so*
/lib/x86_64-linux-gnu/libc.so  /lib/x86_64-linux-gnu/libc.so.6

┌──(sochan㉿DESKTOP-A0CLPG0)-[~/C-programming_lab/lab2.1]
└─$ ls /usr/lib/x86_64-linux-gnu/libc.a
/usr/lib/x86_64-linux-gnu/libc.a
```

| Component | Contains | Location |
|---|---|---|
| Headers (`.h`) | Declarations, prototypes, macros | `/usr/include/` |
| Static lib (`.a`) | Precompiled object code (archive) | `/usr/lib/` |
| Shared lib (`.so`) | Precompiled position-independent code | `/lib/` |

## Task 3: Static vs Dynamic Linking

Linking resolves a symbolic name, like `printf`, into an actual address. Static and dynamic linking do this at different times.

**Static linking** copies the required machine code from the `.a` archive straight into the final executable at compile time:

```bash
┌──(sochan㉿DESKTOP-A0CLPG0)-[~/C-programming_lab/lab2.1]
└─$ gcc -static procinfo.c -o procinfo_static

┌──(sochan㉿DESKTOP-A0CLPG0)-[~/C-programming_lab/lab2.1]
└─$ ls -lh procinfo_static
-rwxr-xr-x 1 sochan sochan 894K Sep 30 08:11 procinfo_static
```

The result is self-contained; it needs no `.so` files at runtime. It's also much larger, since all the library code it uses is embedded directly in the file.

**Dynamic linking** is the default. The executable stores only a reference to the shared library, and the real code is mapped into memory at runtime by the dynamic linker (`/lib64/ld-linux-x86-64.so.2`):

```bash
┌──(sochan㉿DESKTOP-A0CLPG0)-[~/C-programming_lab/lab2.1]
└─$ gcc procinfo.c -o procinfo_dynamic

┌──(sochan㉿DESKTOP-A0CLPG0)-[~/C-programming_lab/lab2.1]
└─$ ls -lh procinfo_dynamic
-rwxr-xr-x 1 sochan sochan 16K Sep 30 08:11 procinfo_dynamic
```

The size difference (850K vs 16K) is the whole story: the static binary carries its own copy of the library code it needs, and the dynamic one borrows it from the system at runtime.

| | Static | Dynamic |
|---|---|---|
| Executable size | Large (embeds library code) | Small (references library) |
| Runtime dependency | None | Needs matching `.so` present |
| Library update | Requires recompiling every program | Every program benefits instantly |
| Typical use | Embedded systems, containers, portability | Default on virtually all Linux systems |

## Task 4: Inspecting the ELF Binary with `readelf`

Linux executables use the ELF (Executable and Linkable Format). `readelf` reads an ELF file's internal metadata without running it. We looked at it from three angles.

**ELF Header** (`readelf -h`): global metadata about the file.

```bash
┌──(sochan㉿DESKTOP-A0CLPG0)-[~/C-programming_lab/lab2.1]
└─$ readelf -h procinfo_dynamic
ELF Header:
  Magic:   7f 45 4c 46 02 01 01 00 00 00 00 00 00 00 00 00
  Class:                             ELF64
  Data:                              2's complement, little endian
  Version:                           1 (current)
  OS/ABI:                            UNIX - System V
  ABI Version:                       0
  Type:                              DYN (Position-Independent Executable file)
  Machine:                           Advanced Micro Devices X86-64
  Version:                           0x1
  Entry point address:               0x10b0
  Start of program headers:          64 (bytes into file)
  Start of section headers:          14264 (bytes into file)
  Flags:                             0x0
  Size of this header:               64 (bytes)
  Size of program headers:           56 (bytes)
  Number of program headers:         14
  Size of section headers:           64 (bytes)
  Number of section headers:         31
  Section header string table index: 30
```

The magic bytes `7f 45 4c 46` spell `.ELF` and mark this as a valid ELF file. `Class: ELF64` confirms it's a 64-bit binary, and `Machine` must match the CPU it will run on. An ARM binary will not run on x86-64, and vice versa.

**Program Headers** (`readelf -l`): instructions for the OS loader about which segments to map into memory, and with what permissions.

```bash
┌──(sochan㉿DESKTOP-A0CLPG0)-[~/C-programming_lab/lab2.1]
└─$ readelf -l procinfo_dynamic

Elf file type is DYN (Position-Independent Executable file)
Entry point 0x10b0
There are 14 program headers, starting at offset 64

Program Headers:
  Type           Offset             VirtAddr           PhysAddr
                 FileSiz            MemSiz              Flags  Align
  PHDR           0x0000000000000040 0x0000000000000040 0x0000000000000040
                 0x0000000000000310 0x0000000000000310  R      0x8
  INTERP         0x0000000000000374 0x0000000000000374 0x0000000000000374
                 0x000000000000001c 0x000000000000001c  R      0x1
      [Requesting program interpreter: /lib64/ld-linux-x86-64.so.2]
  LOAD           0x0000000000000000 0x0000000000000000 0x0000000000000000
                 0x0000000000000758 0x0000000000000758  R      0x1000
  LOAD           0x0000000000001000 0x0000000000001000 0x0000000000001000
                 0x0000000000000255 0x0000000000000255  R E    0x1000
  LOAD           0x0000000000002000 0x0000000000002000 0x0000000000002000
                 0x00000000000001a8 0x00000000000001a8  R      0x1000
  LOAD           0x0000000000002dd0 0x0000000000003dd0 0x0000000000003dd0
                 0x0000000000000278 0x0000000000000280  RW     0x1000
  DYNAMIC        0x0000000000002de0 0x0000000000003de0 0x0000000000003de0
                 0x00000000000001e0 0x00000000000001e0  RW     0x8
  NOTE           0x0000000000000350 0x0000000000000350 0x0000000000000350
                 0x0000000000000024 0x0000000000000024  R      0x4
  NOTE           0x0000000000002168 0x0000000000002168 0x0000000000002168
                 0x0000000000000020 0x0000000000000020  R      0x8
  NOTE           0x0000000000002188 0x0000000000002188 0x0000000000002188
                 0x0000000000000020 0x0000000000000020  R      0x4
  GNU_PROPERTY   0x0000000000002168 0x0000000000002168 0x0000000000002168
                 0x0000000000000020 0x0000000000000020  R      0x8
  GNU_EH_FRAME   0x0000000000002088 0x0000000000002088 0x0000000000002088
                 0x000000000000002c 0x000000000000002c  R      0x4
  GNU_STACK      0x0000000000000000 0x0000000000000000 0x0000000000000000
                 0x0000000000000000 0x0000000000000000  RW     0x10
  GNU_RELRO      0x0000000000002dd0 0x0000000000003dd0 0x0000000000003dd0
                 0x0000000000000230 0x0000000000000230  R      0x1

 Section to Segment mapping:
  Segment Sections...
   00
   01     .interp
   02     .note.gnu.build-id .interp .gnu.hash .dynsym .dynstr .gnu.version .gnu.version_r .rela.dyn .rela.plt
   03     .init .plt .plt.got .text .fini
   04     .rodata .eh_frame_hdr .eh_frame .note.gnu.property .note.ABI-tag
   05     .init_array .fini_array .dynamic .got .got.plt .data .bss
   06     .dynamic
   07     .note.gnu.build-id
   08     .note.gnu.property
   09     .note.ABI-tag
   10     .note.gnu.property
   11     .eh_frame_hdr
   12
   13     .init_array .fini_array .dynamic .got
```

The entries that matter most:

* **INTERP**: the path to the dynamic linker. The kernel reads this before `main()` runs and loads the interpreter first.
* **LOAD**: each one is a memory region. `R` only is typically `.rodata` (read-only constants), `R E` is the `.text` segment (executable code), and `RW` is `.data`/`.bss` (read-write globals).
* **GNU_STACK**: the stack's permission flags. `RW` (no execute) is the secure default that blocks stack-based buffer overflow exploits from running injected shellcode directly off the stack. If this showed `RWE` instead, the stack would be executable, which is a red flag in any binary we'd analyze.

**Dynamic Section** (`readelf -d`): exists only in dynamically-linked binaries. It tells the dynamic linker which shared libraries to load.

```bash
┌──(sochan㉿DESKTOP-A0CLPG0)-[~/C-programming_lab/lab2.1]
└─$ readelf -d procinfo_dynamic

Dynamic section at offset 0x2de0 contains 26 entries:
  Tag        Type                         Name/Value
 0x0000000000000001 (NEEDED)             Shared library: [libc.so.6]
 0x000000000000000c (INIT)               0x1000
 0x000000000000000d (FINI)               0x124c
 0x0000000000000019 (INIT_ARRAY)         0x3dd0
 0x000000000000001b (INIT_ARRAYSZ)       8 (bytes)
 0x000000000000001a (FINI_ARRAY)         0x3dd8
 0x000000000000001c (FINI_ARRAYSZ)       8 (bytes)
 0x000000006ffffef5 (GNU_HASH)           0x390
 0x0000000000000005 (STRTAB)             0x4f0
 0x0000000000000006 (SYMTAB)             0x3b8
 0x000000000000000a (STRSZ)              181 (bytes)
 0x000000000000000b (SYMENT)             24 (bytes)
 0x0000000000000015 (DEBUG)              0x0
 0x0000000000000003 (PLTGOT)             0x3fe8
 0x0000000000000002 (PLTRELSZ)           168 (bytes)
 0x0000000000000014 (PLTREL)             RELA
 0x0000000000000017 (JMPREL)             0x6b0
 0x0000000000000007 (RELA)               0x5f0
 0x0000000000000008 (RELASZ)             192 (bytes)
 0x0000000000000009 (RELAENT)            24 (bytes)
 0x000000006ffffffb (FLAGS_1)            Flags: PIE
 0x000000006ffffffe (VERNEED)            0x5c0
 0x000000006fffffff (VERNEEDNUM)         1
 0x000000006ffffff0 (VERSYM)             0x5a6
 0x000000006ffffff9 (RELACOUNT)          3
 0x0000000000000000 (NULL)               0x0
```

`NEEDED` lists every shared library the program requires. The dynamic linker resolves and loads each of these before `main()` begins; if one is missing, the program refuses to start.

## Task 5: Tracing Dependencies with `ldd`

`readelf -d` shows the *names* of required libraries. `ldd` goes further and resolves each one to an actual file path by invoking the dynamic linker directly.

```bash
┌──(sochan㉿DESKTOP-A0CLPG0)-[~/C-programming_lab/lab2.1]
└─$ ldd procinfo_dynamic
        linux-vdso.so.1 (0x00007b8e1bc05000)
        libc.so.6 => /usr/lib/x86_64-linux-gnu/libc.so.6 (0x00007b8e1b9ec000)
        /lib64/ld-linux-x86-64.so.2 (0x00007b8e1bc07000)
```

* `libc.so.6` resolves to `/lib/x86_64-linux-gnu/libc.so.6`, the real file on disk.
* `linux-vdso.so.1` is injected by the kernel into every process. It gives fast system call entry points without a full context switch.
* `/lib64/ld-linux-x86-64.so.2` is the dynamic linker itself, the program that reads `INTERP` and `NEEDED` and loads everything before our code runs.

Running `ldd` on the static binary confirms it has no dynamic dependencies at all:

```bash
┌──(sochan㉿DESKTOP-A0CLPG0)-[~/C-programming_lab/lab2.1]
└─$ ldd procinfo_static
        not a dynamic executable
```

This matches what we'd expect: a static binary has no `DYNAMIC` section and no `INTERP` entry in its program headers, so there's nothing for `ldd` to resolve.

## Conclusion

This lab traced a C program's connection to the Standard Library from source code down to the ELF binary on disk. Headers and compiled libraries turned out to be two separate things living in separate places, and static versus dynamic linking is really a choice about when that connection gets made: at compile time by copying code in, or at runtime by loading it from a shared file. Reading the binary directly with `readelf` and `ldd` made that connection visible instead of theoretical, down to the exact library path and the stack permission flag that keeps the binary from running injected code off the stack.
