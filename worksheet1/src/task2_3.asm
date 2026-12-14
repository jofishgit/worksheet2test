; task2_3.asm - fill the array with 1 to 100, ask for a range, then sum just that range
%include "asm_io.inc"

%define SIZE 100

segment .data
    prompt_start db "Enter the start of the range (1-100): ", 0
    prompt_end   db "Enter the end of the range (1-100): ", 0
    msg_a        db "The sum of ", 0
    msg_b        db " to ", 0
    msg_c        db " is: ", 0
    err_range    db "Error: the range must satisfy 1 <= start <= end <= 100.", 0

segment .bss
    array       resd SIZE
    range_start resd 1
    range_end   resd 1
    total       resd 1

segment .text
    global asm_main
asm_main:
    enter 0,0
    pusha

    ; ---- fill: array[i] = i + 1 ----
    xor ecx, ecx
fill_loop:
    mov eax, ecx
    inc eax
    mov [array + ecx*4], eax
    inc ecx
    cmp ecx, SIZE
    jl  fill_loop

    ; ---- ask for the range ----
    mov eax, prompt_start
    call print_string
    call read_int
    mov [range_start], eax

    mov eax, prompt_end
    call print_string
    call read_int
    mov [range_end], eax

    ; ---- validate: 1 <= start <= end <= SIZE ----
    mov eax, [range_start]          ; eax = start
    mov ebx, [range_end]            ; ebx = end
    cmp eax, 1
    jl  bad_range
    cmp ebx, SIZE
    jg  bad_range
    cmp eax, ebx
    jg  bad_range

    ; ---- sum array[start-1] .. array[end-1] ----
    xor edx, edx                    ; edx = running total
    mov ecx, eax
    dec ecx                         ; ecx = index of the first number = start - 1
range_loop:
    add edx, [array + ecx*4]
    inc ecx
    cmp ecx, ebx                    ; last index is end - 1, so stop when ecx == end
    jl  range_loop
    mov [total], edx

    mov eax, msg_a
    call print_string
    mov eax, [range_start]
    call print_int
    mov eax, msg_b
    call print_string
    mov eax, [range_end]
    call print_int
    mov eax, msg_c
    call print_string
    mov eax, [total]
    call print_int
    call print_nl
    jmp finished

bad_range:
    mov eax, err_range
    call print_string
    call print_nl

finished:
    popa
    mov eax, 0
    leave
    ret