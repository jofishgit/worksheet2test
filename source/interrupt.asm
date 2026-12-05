extern interrupt_handler
global interrupt_handler_irq1

%macro no_error_interrupt_handler 1
global interrupt_handler_%1
interrupt_handler_%1:
    push dword 0
    push dword %1
    jmp common_interrupt_handler
%endmacro

common_interrupt_handler:
    push ebp
    push edi
    push esi
    push edx
    push ecx
    push ebx
    push eax

    call interrupt_handler

    add esp, 28
    pop eax
    add esp, 4
    iret

no_error_interrupt_handler 33
