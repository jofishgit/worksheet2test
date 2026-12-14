# Operating Systems – Worksheet 1: An echo of Assembler

Student ID: 25017250

## Repository layout
- `src/` – assembler and C source (`asm_io.asm`, `asm_io.inc`, `driver.c`, `task1.asm`, `task1_2.asm`)
- `screenshots/` – screenshots of the programs actually running
- `Makefile` – builds all programs

## Task 1

### How the programs are built
`driver.c` is a C program whose `main` calls `asm_main`, which is written in assembler.

```
nasm -f elf asm_io.asm -o asm_io.o
gcc -m32 -c driver.c -o driver.o
nasm -f elf task1.asm -o task1.o
gcc -m32 driver.o task1.o asm_io.o -o task1
```



The first command in this code assembles the I/O library into the `asm_io.o`. `-f elf` chooses the 32-bit ELF ibject formwat and then adds `-o` to the name of the output. the second part of the code compules the c driver with `-c`, compiling without linking, giving us the `driver.o`. the third part assembles my program into `task1.o`, and the last links the three objects into an executable called `task1`. gcc calls the linker and then adds the c start up code to actually run `main`, whcih then calls `asm_main`.

I need to use `m32` because the server is 64-bit, whilst the assembler runs on 32-bit x86, and without all the objects being the same width, they wont link.

### Program 1: `task1.asm`

This program adds 15 and 6, whcih are two integers we have stored in memory, and then prints the result. The two inputs are in `.data` because they dont have any starting values, the result is in `.bss`, where a 4-byte slot is reserved. This slot also has no starting value.

```nasm
mov eax, [integer1]
add eax, [integer2]
mov [result], eax
call print_int
```


- `mov eax, [integer1]`:  the square brackets pretty much mean "the content of the memory is here", which loads 15 into `eax`
- `add eax, [integer2]`: adds the 6 stored at `integer2`, so `eax` becomes 21
- `mov [result], eax`: stores `eax` into the memory at `result`
- `call print_int`: a


## Task 2

### Program 1: `task2_1.asm` (name and welcome)

The program asks for a name and then it asks for a number. if the number is 51-99, it prints welcome the number selected amount of times, otherwise it prints error. 

This reads the string one charecther at a time, with the function `read_char` until Enter. Then, each char is put into a a bugger and a 0 is added at the very end to make sure `print_string` knows where to stop. the buffer size si 63, and if there is any extra characters, they are read and thrown away to prevent overflow errors. 

```nasm
read_name:
    call read_char
    cmp eax, -1
    je  name_done
    cmp eax, 10
    je  name_done
    cmp ebx, NAME_MAX
    jae read_name
    mov [user_name + ebx], al
    inc ebx
    jmp read_name
```

```nasm
    cmp ecx, 50
    jle too_small
    cmp ecx, 100
    jge too_big
```

`cmp` compares the two values and then sets the flag, alongside the conditional jump after the flags, and the jumps are signed so that 0 and negative numbers are seen as too small. `ecx` hold the count for the welcome loop, and `dec ecx`, `jnz welcome_loop` repeats until it reaches 0. in addtion to this, `dec ecx` has no brackets at all due to the fact `print_string` needs the adress of the buffer, not the actual contents of it.

![task2_1 error and valid runs](screenshots/task2_1.png)


I started testing with 50,51,99,100, 0 and -5 and a 200 char name, and an empty name. `grep -c Welcome` confirmed my program worked

### Program 2: `task2_2.asm` (sum of an array)

The program reserves an array. this array contains 100 four-byte integers in `.bss`. it then fills it with 1 to 100 in a loop, then adds them up at the end in a second loop, to print the total 5050 

```nasm
fill_loop:
    mov eax, ecx
    inc eax
    mov [array + ecx*4], eax
    inc ecx
    cmp ecx, SIZE
    jl  fill_loop
```

`ecx` is an index and because each of the elements is 4 bytes wide, the element *i* is actually at `array + ecx*4.` The loop then repeats while `size` is below index, and then defined with `%define`. The sum loop is similiar, but `add eax, [array + ecx*4]` adds all the elements into the final running total.

![task2_2 output](screenshots/task2_2.png)

### Program 3: `task2_3.asm` (sum of a range)

this part of the propgram is an extenstion to the last. It fills the array and then asks for a stard and a end. It checks if both of these are valid, and sums only that part. The way we define the valid range is if 1 <= start <= end <= 100, if anthtung else an arror is printed and we never start the sum

```nasm
    cmp eax, 1
    jl  bad_range
    cmp ebx, SIZE
    jg  bad_range
    cmp eax, ebx
    jg  bad_range
```

```nasm
    mov ecx, eax
    dec ecx
range_loop:
    add edx, [array + ecx*4]
    inc ecx
    cmp ecx, ebx
    jl  range_loop
```


the array is zero indexed, so the number *n* is at index *n* -1. in addition, the loop is purposefully started at `start -1` and then stops when the index = `end`. we do this so yhr last element is added at index `end - 1`. This with the validation, it guarentees that the loop runs at least once.

![task2_3 valid and error runs](screenshots/task2_3.png)

I tested this by sumbmitting different values. 1 to 100 gives 5050, 1 to 10 gives 55, 50 to 60 gives 605, 5 to 5 gives 5 and 100 to 100 gives 100. The ranges 60 to 50, 0 to 10 and 1 to 101 all give the error.

## Task 3: Makefile

the `Makefile` is in the repo root, and makes sure all 5 programs are built. running `make` builds the first rule called `all`, which every program relies on.

```make
$(PROGS): src/%: src/%.o src/driver.o src/asm_io.o
	$(CC) $(CFLAGS) $^ -o $@

src/%.o: src/%.asm src/asm_io.inc
	$(NASM) $(NFLAGS) $< -o $@
```

[draft]
- rule one is a static pattern rile which links every program from its own object. It then adds `driver.o` and asm_io.o`
- the second rule is a pattern rule that assembles all `.asm` inot a `.o` file, when `$<` is the first rule.
- `-I src/` tells `nasm` hwhere `asm_io.inc` is. we do this because `make` runs from the root, and `nasm` searches the directory of where it is run.
- `make` only rebuilds what has been changed since the last run, so a second run doesnt actualyl do anything. `make clean` deletes all the objects and excebutables and then clean is devlared `.PHONY`. this is because its an action rather then a file/
- lines must start with a tab, not spaces.

![make building everything](screenshots/task3_make.png)