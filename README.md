# C Compilation Stages

Task: compile a C program through each stage — Preprocessing, Compiling, Assembling, Linking — and capture the output at every step.

## Source Code (`test.c`)

```c
#include<stdio.h>

int main(){
	char user[10];
	printf("Enter username: ");
	scanf("%s", user);
	printf(" Your username is : %s", user);
	return 0;
}
```

## Stages

| Stage | Command | Output File | Purpose |
|---|---|---|---|
| 1. Preprocessing | `gcc -E test.c -o test.i` | `.i` | Expand headers & macros |
| 2. Compiling | `gcc -S test.i -o test.s` | `.s` | Generate Assembly code |
| 3. Assembling | `gcc -c test.s -o test.o` | `.o` | Create object file |
| 4. Linking | `gcc test.o -o test` | `.exe`/`a.out` | Final executable |

## Screenshots

**Source code**


![C code](Screenshots/C-code.png)

Simple program that takes a username input and prints it back.

**1. Preprocessing**


![Preprocessing](Screenshots/1_preprocessing.png)

`gcc -E test.c -o test.i` expands all headers and macros. `head -20 test.i` shows the expanded content of `stdio.h` getting pulled in at the top of the file.

**2. Compiling**


![Compiling](Screenshots/2_compiling.png)

`gcc -S test.i -o test.s` converts the preprocessed code into Assembly. `cat test.s` shows the generated Assembly instructions for `main()`, including calls to `printf` and `scanf`.

**3. Assembling**


![Assembling](Screenshots/3_assembling.png)

`gcc -c test.s -o test.o` converts the Assembly into an object file (machine code). `objdump -d test.o` disassembles it to show the raw instructions.

**4. Linking / Final Run**


![Final](Screenshots/4_final.png)

`gcc test.o -o test` links the object file with required libraries to produce the final executable `test`. Running `./test` prompts for a username and prints it back, confirming the program works end to end.

## Notes

Preprocessing → Compile → Assemble → Link happens automatically when you just run `gcc test.c -o test`; each stage above was run manually with separate flags to inspect the intermediate output.
