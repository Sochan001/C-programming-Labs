# C Programming Labs

A collection of C programming lab exercises, code and practical work completed while learning C and operating system concepts.

## Repository Structure

```text
C-programming-Labs/
├── Lab-1/        # GCC compilation stages
├── Lab-2/        # Processes, PID, PPID and exit codes
├── Lab-3/        # Static and dynamic linking, ELF inspection
├── Lab-4/        # Data type sizes and variable addresses
├── Lab-4.1/      # Text and data segments with GDB
├── Lab-4.2/      # BSS, stack and heap with GDB
├── OS_5_Lab/     # Function arguments and return values
├── OS_6_Lab/     # Process creation with fork() and wait()
├── arrays/       # Arrays, strings, pointers and structures
├── threads/      # Race conditions and mutex locks
└── README.md
```

Each folder contains the source files for that topic, and the lab folders include their own notes.

## Goals

- Practice C through hands-on lab exercises
- Strengthen problem-solving and programming fundamentals
- Learn to compile, run and debug C programs
- Explore how programs use memory and system resources at runtime
- Understand concurrency bugs and how to prevent them

## Tools

- **Language:** C
- **Compiler:** GCC
- **Debugger:** GDB
- **Environment:** Linux, and Windows with w64devkit

## Compiling and Running

```bash
gcc program.c -o program
./program
```

For programs that use threads:

```bash
gcc program.c -o program -pthread
```

For debugging:

```bash
gcc -g program.c -o program
gdb ./program
```

## Notes

- This repository is for learning, practice and coursework.
- Solutions may be refined as my understanding improves.

## Author

**Sochan Dangol**

GitHub: [@Sochan001](https://github.com/Sochan001)
