; **************************************************************************** ;
;                                                                              ;
;                                                         :::      ::::::::    ;
;    isr.s                                              :+:      :+:    :+:    ;
;                                                     +:+ +:+         +:+      ;
;    By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+         ;
;                                                 +#+#+#+#+#+   +#+            ;
;    Created: 2026/11/24 23:01:27 by lumugot           #+#    #+#              ;
;    Updated: 2026/12/14 21:58:05 by lumugot          ###   ########.fr        ;
;                                                                              ;
; **************************************************************************** ;

BITS 32

extern isr_handler

%macro STUB 3
%1:
%if %3 == 0
    push dword 0
%endif
    push dword %2
    jmp isr_common_stub
%endmacro

section .text

STUB isr0,  0,  0
STUB isr1,  1,  0
STUB isr2,  2,  0
STUB isr3,  3,  0
STUB isr4,  4,  0
STUB isr5,  5,  0
STUB isr6,  6,  0
STUB isr7,  7,  0
STUB isr8,  8,  1
STUB isr9,  9,  0
STUB isr10, 10, 1
STUB isr11, 11, 1
STUB isr12, 12, 1
STUB isr13, 13, 1
STUB isr14, 14, 1
STUB isr15, 15, 0

global	syscall_stub
STUB	syscall_stub, 128, 0

STUB isr16, 16, 0
STUB isr17, 17, 1
STUB isr18, 18, 0
STUB isr19, 19, 0
STUB isr20, 20, 0
STUB isr21, 21, 1
STUB isr22, 22, 0
STUB isr23, 23, 0
STUB isr24, 24, 0
STUB isr25, 25, 0
STUB isr26, 26, 0
STUB isr27, 27, 0
STUB isr28, 28, 0
STUB isr29, 29, 0
STUB isr30, 30, 1
STUB isr31, 31, 0

STUB irq0,  32, 0
STUB irq1,  33, 0
STUB irq2,  34, 0
STUB irq3,  35, 0
STUB irq4,  36, 0
STUB irq5,  37, 0
STUB irq6,  38, 0
STUB irq7,  39, 0
STUB irq8,  40, 0
STUB irq9,  41, 0
STUB irq10, 42, 0
STUB irq11, 43, 0
STUB irq12, 44, 0
STUB irq13, 45, 0
STUB irq14, 46, 0
STUB irq15, 47, 0

isr_common_stub:
    pusha
    xor	 eax, eax
    mov	 ax, ds
    push eax

    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    cld
    push esp
    call isr_handler
    add esp, 4

    pop eax
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    popa
    add esp, 8
    iret

section .data
global isr_stub_table
isr_stub_table:
%assign i 0
%rep 32
    dd isr%+i
%assign i i+1
%endrep
%assign i 0
%rep 16
    dd irq%+i
%assign i i+1
%endrep
