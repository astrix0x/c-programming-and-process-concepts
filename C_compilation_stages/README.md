# C Compilation Stages

Task: compile a C program stage by stage (Preprocessing, Compiling, Assembling, Linking) and take screenshot of each one.

## File Structure

```
C_compilation_stages/
├── Screenshots/
│   ├── C-code.png
│   ├── 1_preprocessing.png
│   ├── 2_compiling.png
│   ├── 3_assembling.png
│   └── 4_final.png
├── test.c
├── test.i
├── test.s
├── test.o
└── test
```

## Source Code (test.c)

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

Simple program, just asks for username and prints it back.

**1. Preprocessing**
![Preprocessing](Screenshots/1_preprocessing.png)

Command: `gcc -E test.c -o test.i`

This just expands all the `#include` and `#define` stuff before actual compiling. Since our code has `stdio.h`, preprocessor copies the whole header into the file. `head -20 test.i` shows this — u can see a bunch of stdio.h lines before our own main() even starts.

**2. Compiling**
![Compiling](Screenshots/2_compiling.png)

Command: `gcc -S test.i -o test.s`

Converts the code into Assembly. `cat test.s` shows stuff like `call printf@PLT` and `call __isoc23_scanf@PLT`, basically our printf/scanf turned into Assembly instructions.

**3. Assembling**
![Assembling](Screenshots/3_assembling.png)

Command: `gcc -c test.s -o test.o`

Converts the Assembly into actual machine code, aka object file. `objdump -d test.o` lets us see raw instructions like `push %rbp`, `mov %rsp,%rbp` etc.

**4. Linking / Final Run**
![Final](Screenshots/4_final.png)

Command: `gcc test.o -o test`

Links everything with the needed libraries and makes the final executable. Ran `./test`, typed "Frosty" as username, it printed back correctly — so it works fine.

## Notes

Normally `gcc test.c -o test` does all 4 stages automatically in one shot. Here we did it manually one by one just to see what happens in between.
