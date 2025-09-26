# C - Function Wrapping in C

This repository demonstrates how you can wrap C functions like `malloc` with custom implementations without modifying the original source code. This technique is particularly useful for testing, debugging, and monitoring memory allocations.

## How Function Wrapping Works

When a C program is compiled, the compiler generates object files from the source code. These object files contain references to functions that are resolved by the linker when creating the final executable.

### Compiler: Dynamic Symbol Table

When you compile a C program that uses `malloc`, the compiler does not include the actual implementation of `malloc` in the object file. Instead, it creates a reference in the dynamic symbol table:

```bash
$ objdump -T application 

application:     file format elf64-x86-64

DYNAMIC SYMBOL TABLE:
0000000000000000      DF *UND*  0000000000000000 (GLIBC_2.34) __libc_start_main
0000000000000000  w   D  *UND*  0000000000000000  Base        _ITM_deregisterTMCloneTable
0000000000000000      DF *UND*  0000000000000000 (GLIBC_2.2.5) puts
0000000000000000      DF *UND*  0000000000000000 (GLIBC_2.2.5) printf
0000000000000000  w   D  *UND*  0000000000000000  Base        __gmon_start__
0000000000000000      DF *UND*  0000000000000000 (GLIBC_2.2.5) malloc
0000000000000000      DF *UND*  0000000000000000 (GLIBC_2.2.5) exit
0000000000000000  w   D  *UND*  0000000000000000  Base        _ITM_registerTMCloneTable
0000000000000000  w   DF *UND*  0000000000000000 (GLIBC_2.2.5) __cxa_finalize
```

The `UND` marking indicates that `malloc` is an undefined symbol that will be resolved at runtime by the C standard library.

### Linker: Building the Executable

The linker is responsible for combining multiple object files and libraries into a single executable program. During this process, it performs several important tasks:

1. **Symbol Resolution**: The linker matches function calls with their implementations by resolving symbols across object files.

2. **Address Assignment**: It assigns memory addresses to functions and variables, determining where they will be located in the executable's memory space.

3. **Library Inclusion**: The linker pulls in required functions from standard libraries. For functions like `malloc`, it normally links to the implementation provided by the C standard library (e.g., glibc).

4. **Dynamic Linking Setup**: For dynamically linked executables, the linker sets up references that will be resolved at runtime by the dynamic linker.

When your program calls `malloc`, the default behavior is for the linker to connect these calls to the standard implementation in libc. However, by using special linker flags, we can override this default behavior and substitute our own implementation.

### Instructing the Linker to Use Our Implementation

To replace a function like `malloc` with our own implementation, we use the `--wrap` linker flag. This flag tells the linker to:

1. Replace all calls to the specified function (e.g., `malloc`) with calls to `__wrap_malloc`
2. Make the original function available as `__real_malloc`

#### Steps to Wrap a Function:

1. **Create a wrapper function** named `__wrap_functionName` in your code
2. **Declare the original function** with `extern void* __real_functionName(...)` to access it
3. **Add linker flags** when building your application

## Example: Wrapping malloc

Here's how to implement a custom malloc wrapper:

```c
#include <stdio.h>
#include <stdlib.h>

/* Important: You must declare __real_malloc to access the original function */
extern void* __real_malloc(size_t size);

void* __wrap_malloc(size_t size) {
    printf("Wrapped malloc called with size: %zu\n", size);
    return __real_malloc(size);
}
```

### Compilation

When compiling your program, add the `--wrap=malloc` linker flag:

```bash
gcc your_program.c -Wl,--wrap=malloc -o your_program
```

### With CMake

In a CMake project, add the linker flag like this:

```cmake
target_link_options(your_target PRIVATE "-Wl,--wrap=malloc")
```

## Important Notes

1. The `extern void* __real_malloc(size_t size);` declaration is **required** to access the original function implementation
2. Without this declaration, your wrapper won't be able to properly allocate memory
3. You can wrap multiple functions by adding additional `--wrap` flags
4. This technique works with any function, not just malloc

## Use Cases

- Injecting failures for testing error handling
- Debugging memory allocations
- Detecting memory leaks
- Logging function calls
- Performance profiling
