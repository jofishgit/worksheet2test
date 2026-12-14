; task2_2.asm - fill an array with the numbers 1 to 100, then sum it
%include "asm_io.inc"

%define SIZE 100

segment .data
    msg_sum db "The sum of the numbers 1 to 100 is: ", 0

segment .bss
    array resd SIZE                 ; 100 four-byte integers
    total resd 1

segment .text
    global asm_main
asm_main:
    enter 0,0
    pusha

    ; ---- fill: array[i] = i + 1 ----
    xor ecx, ecx                    ; ecx = i = 0
fill_loop:
    mov eax, ecx
    inc eax                         ; eax = i + 1
    mov [array + ecx*4], eax        ; each element is 4 bytes wide
    inc ecx
    cmp ecx, SIZE
    jl  fill_loop                   ; repeat while i < SIZE

    ; ---- sum the array ----
    xor eax, eax                    ; eax = running total
    xor ecx, ecx                    ; i = 0
sum_loop:
    add eax, [array + ecx*4]
    inc ecx
    cmp ecx, SIZE
    jl  sum_loop
    mov [total], eax

    mov eax, msg_sum
    call print_string
    mov eax, [total]
    call print_int
    call print_nl

    popa
    mov eax, 0
    leave
    ret