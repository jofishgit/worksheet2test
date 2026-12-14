; task2_1.asm - ask for a name and a number (51-99), then print a welcome that many times
%include "asm_io.inc"

%define NAME_MAX 63                 ; longest name we keep (one more byte for the 0 terminator)

segment .data
    prompt_name  db "Enter your name: ", 0
    prompt_count db "How many times should I welcome you (51-99)? ", 0
    welcome_a    db "Welcome, ", 0
    welcome_b    db "!", 0
    err_small    db "Error: the number must be greater than 50.", 0
    err_big      db "Error: the number must be less than 100.", 0

segment .bss
    user_name resb NAME_MAX + 1     ; name buffer (characters + terminating 0)

segment .text
    global asm_main
asm_main:
    enter 0,0
    pusha

    ; ---- read the name one character at a time ----
    mov eax, prompt_name
    call print_string

    xor ebx, ebx                    ; ebx = how many characters stored so far
read_name:
    call read_char                  ; next character comes back in eax
    cmp eax, -1                     ; end of input?
    je  name_done
    cmp eax, 10                     ; Enter (newline) ends the name
    je  name_done
    cmp ebx, NAME_MAX               ; buffer full? throw the character away
    jae read_name
    mov [user_name + ebx], al       ; store the character
    inc ebx
    jmp read_name
name_done:
    mov byte [user_name + ebx], 0   ; terminate the string so print_string can stop

    ; ---- read and check the number ----
    mov eax, prompt_count
    call print_string
    call read_int                   ; number comes back in eax
    mov ecx, eax                    ; ecx = count (also our loop counter)

    cmp ecx, 50
    jle too_small                   ; signed compare: 50, 0 and negatives all land here
    cmp ecx, 100
    jge too_big

    ; ---- print the welcome ecx times ----
welcome_loop:
    mov eax, welcome_a
    call print_string
    mov eax, user_name              ; the address of the buffer, not its contents
    call print_string
    mov eax, welcome_b
    call print_string
    call print_nl
    dec ecx
    jnz welcome_loop
    jmp finished

too_small:
    mov eax, err_small
    call print_string
    call print_nl
    jmp finished

too_big:
    mov eax, err_big
    call print_string
    call print_nl

finished:
    popa
    mov eax, 0
    leave
    ret