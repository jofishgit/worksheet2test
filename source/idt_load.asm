global idt_load

; idt_load - loads the Interrupt Descriptor Table (IDT)
; stack: [esp + 4] address of idt_ptr struct
;        [esp    ] return address
idt_load:
    mov eax, [esp + 4]
    lidt [eax]
    ret
