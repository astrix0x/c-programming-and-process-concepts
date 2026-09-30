# C Programming Structure, Compilation, I/O Integration, and Process Concepts

ST5039CMD — Programming and Operating System coursework. Covers C program structure, the 4 GCC compilation stages, static vs dynamic linking with ELF executables, and process lifecycle / OS interaction.

## File Structure

```
c-programming-and-process-concepts/
├── C_compilation_stages/
│   ├── Screenshots/
│   ├── test.c
│   ├── test.i
│   ├── test.s
│   ├── test.o
│   └── test
├── lab2/
│   ├── Screenshots/
│   ├── procinfo.c
│   ├── procinfo
│   ├── procinfo_static
│   └── procinfo_dynamic
├── lab3/
│   ├── Screenshots/
│   ├── task1_alive.c / task1
│   ├── task2_identify.c / task2
│   ├── task3_exit.c / task3
│   ├── task4_input.c / task4
│   └── task5_control.c / task5
└── README.md
```

## Contents

| Folder | Topic |
|---|---|
| [`C_compilation_stages`](./C_compilation_stages) | The 4 GCC compilation stages (Preprocessing → Compiling → Assembling → Linking), done step by step with the .i, .s, .o files in between. |
| [`lab2`](./lab2) | Lab 2 — C Libraries, Linking, and ELF Executable Structure: headers vs libc, static vs dynamic linking, checking binaries with readelf and ldd. |
| [`lab3`](./lab3) | Lab 3 — Investigating Process Lifecycles and OS Interaction: PID/PPID, background processes, exit codes, stdin/stdout, conditional termination. |

Each folder's got its own README with the source code, commands used, screenshots and explanation for that task.
