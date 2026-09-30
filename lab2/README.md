# Lab 2: C Libraries, Linking, and ELF Executable Structure

This lab is about how a C program links to the C Standard Library (libc), where headers and compiled library code actually live on disk, and difference between static vs dynamic linking — checked using `readelf` and `ldd`.

## File Structure

```
lab2/
├── Screenshots/
│   ├── procinfo.png
│   ├── verifyng_location_of_stdio-unistd.png
│   ├── verifying_presence_libc.png
│   ├── dynamic_&_static_Linking.png
│   ├── Elf_header.png
│   ├── program_headers.png
│   ├── dynamic_section.png
│   └── tracing_dependencies.png
├── procinfo.c
├── procinfo
├── procinfo_static
└── procinfo_dynamic
```

## Source Code (procinfo.c)

```c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int main(void)
{
    // Get current process ID
    pid_t my_pid = getpid();
    pid_t my_ppid = getppid();

    // Get current time
    time_t current_time = time(NULL);
    struct tm *time_info = localtime(&current_time);

    // Format and display information
    printf("--- Process Information ---\n");
    printf("My Process ID (PID): %d\n", my_pid);
    printf("Parent Process ID: %d\n", my_ppid);
    printf("Current Time: %s", asctime(time_info));
    printf("Executable Path: /proc/self/exe\n");

    return 0;
}
```

## 1. Running the Program

![procinfo](Screenshots/procinfo.png)

Compiled with `gcc procinfo.c -o procinfo` and ran it with `./procinfo`. It uses `getpid()`, `getppid()` from unistd.h, `time()`/`localtime()` from time.h, and `printf()`/`asctime()` from stdio.h — all part of libc — to print out process info live.

## 2. Checking Header File Locations

![Header check](Screenshots/verifyng_location_of_stdio-unistd.png)

Headers only got declarations, not actual code. `ls /usr/include/stdio.h /usr/include/unistd.h` shows both headers exist there. `grep "printf" /usr/include/stdio.h` and `grep "getpid" /usr/include/unistd.h` shows the function prototypes — tells compiler what the function looks like, but doesn't have the real code.

## 3. Checking libc Exists

![libc check](Screenshots/verifying_presence_libc.png)

The real compiled code for printf/getpid etc lives in library files, not headers. `ls /lib/x86_64-linux-gnu/libc.so*` shows `libc.so.6` (shared lib) exists, and `ls /usr/lib/x86_64-linux-gnu/libc.a` shows `libc.a` (static lib) exists too.

## 4. Static vs Dynamic Linking

![Static vs dynamic](Screenshots/dynamic_&_static_Linking.png)

`gcc -static procinfo.c -o procinfo_static` puts all the library code directly inside the binary at compile time. `gcc procinfo.c -o procinfo_dynamic` just keeps references, gets resolved at runtime. `ls -lh` shows the size diff clearly: `procinfo_static` = **894K**, `procinfo_dynamic` = only **16K**. Static is self contained but way bigger since it carries whole libc code with it.

## 5. ELF Header (readelf -h)

![ELF header](Screenshots/Elf_header.png)

`readelf -h procinfo_dynamic` shows basic info about the file — `Class: ELF64` (64-bit), `Machine: Advanced Micro Devices X86-64`, `Type: DYN (Position-Independent Executable file)`. Confirms this is a dynamically linked executable, not a static one.

## 6. Program Headers (readelf -l)

![Program headers](Screenshots/program_headers.png)

`readelf -l procinfo_dynamic` shows the segments that get loaded into memory. `INTERP` points to `/lib64/ld-linux-x86-64.so.2` — this is the dynamic linker that runs before main() even starts. The `LOAD` segments are different memory regions (R = read only, R E = executable code, RW = read-write data). `GNU_STACK` shows `RW` not `RWE`, meaning stack is not executable — that's the safe default so buffer overflow attacks can't run code from the stack.

## 7. Dynamic Section (readelf -d)

![Dynamic section](Screenshots/dynamic_section.png)

`readelf -d procinfo_dynamic` shows what the dynamic linker needs. Main thing here is `NEEDED → Shared library: [libc.so.6]` — means libc.so.6 has to be loaded before main() runs or program won't even start.

## 8. Tracing Dependencies (ldd)

![Tracing dependencies](Screenshots/tracing_dependencies.png)

`ldd procinfo_dynamic` shows actual file paths for the needed libraries — `libc.so.6 => /usr/lib/x86_64-linux-gnu/libc.so.6` and the dynamic linker itself. Running `ldd procinfo_static` instead just says `not a dynamic executable`, since static binary doesn't need any shared library at runtime.

## Knowledge Check

**1. What is the fundamental difference between a C header file and a shared library?**
Header file just has declarations (function prototypes, macros etc), no real code. Shared library has the actual compiled machine code that gets loaded at runtime.

**2. What is static and dynamic linking?**
Static linking = library code gets copied directly into the executable at compile time, makes it big but self contained. Dynamic linking = executable just keeps references, actual code loads at runtime from a shared .so file, makes it small.

**3. What is ELF Header? Write down commands to check headers.**
ELF header is basically the first part of an ELF file, has info like is it valid, 32/64 bit, which CPU, entry point etc. Checked using `readelf -h <file>`.

**4. What does "bookmark" mean? Provide example.**
Doesn't really relate to this lab's content, probably a typo in the question.

**5. Documentation.**
This README + the code and screenshots in this folder is the documentation, pushed to GitHub.
