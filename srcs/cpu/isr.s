; **************************************************************************** ;
;                                                                              ;
;                                                         :::      ::::::::    ;
;    isr.s                                              :+:      :+:    :+:    ;
;                                                     +:+ +:+         +:+      ;
;    By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+         ;
;                                                 +#+#+#+#+#+   +#+            ;
;    Created: 2026/11/24 23:01:27 by lumugot           #+#    #+#              ;
;    Updated: 2026/11/25 09:34:28 by lumugot          ###   ########.fr        ;
;                                                                              ;
; **************************************************************************** ;

BITS 32

extern isr_handler

%macro ISR_NOERR 1
isr%1:
    push dword 0
    push dword %1
    jmp isr_common_stub
%endmacro

%macro ISR_ERR 1
isr%1:
    push dword %1
    jmp isr_common_stub
%endmacro

section .text               ; section de code

ISR_NOERR 0                 ; division par zéro
ISR_NOERR 1                 ; debug
ISR_NOERR 2                 ; interruption non masquable
ISR_NOERR 3                 ; breakpoint
ISR_NOERR 4                 ; overflow
ISR_NOERR 5                 ; bound range exceeded
ISR_NOERR 6                 ; instruction invalide
ISR_NOERR 7                 ; coprocesseur absent
ISR_ERR   8                 ; double fault
ISR_NOERR 9                 ; réservé (ancien)
ISR_ERR   10                ; TSS invalide
ISR_ERR   11                ; segment absent
ISR_ERR   12                ; erreur de pile
ISR_ERR   13                ; protection générale
ISR_ERR   14                ; page fault
ISR_NOERR 15                ; réservé
ISR_NOERR 16                ; erreur x87
ISR_ERR   17                ; alignement
ISR_NOERR 18                ; machine check
ISR_NOERR 19                ; erreur SIMD
ISR_NOERR 20                ; virtualisation
ISR_ERR   21                ; control protection
ISR_NOERR 22                ; réservé
ISR_NOERR 23                ; réservé
ISR_NOERR 24                ; réservé
ISR_NOERR 25                ; réservé
ISR_NOERR 26                ; réservé
ISR_NOERR 27                ; réservé
ISR_NOERR 28                ; réservé
ISR_NOERR 29                ; réservé
ISR_ERR   30                ; sécurité
ISR_NOERR 31                ; réservé

; Sauvegarde l'état, appelle le C, restaure l'état, et ainsi de suite...
isr_common_stub:
    pusha                   ; empile eax, ecx, edx, ebx, esp, ebp, esi, edi
    xor eax, eax            ; eax = 0 (déjà sauvegardé par pusha) pour avoir un ds propre sur 32 bits
    mov ax, ds              ; ax = segment de données du code interrompu
    push eax                ; sauvegarde ce segment sur la pile

    mov ax, 0x10            ; ax = sélecteur du segment de données kernel (GDT ring (index) 2)
    mov ds, ax              ; ds = données kernel
    mov es, ax              ; es = données kernel
    mov fs, ax              ; fs = données kernel
    mov gs, ax              ; gs = données kernel

    cld                     ; direction flag à 0 : l'ABI C l'exige à l'entrée d'une fonction
    push esp                ; argument de isr_handler : adresse du t_registers (sommet de pile actuel)
    call isr_handler        ; appelle le code C
    add esp, 4              ; retire l'argument de la pile (c'est à l'appelant de le faire en cdecl)

    pop eax                 ; récupère le segment de données sauvegardé
    mov ds, ax              ; restaure ds
    mov es, ax              ; restaure es
    mov fs, ax              ; restaure fs
    mov gs, ax              ; restaure gs
    popa                    ; restaure edi, esi, ebp, esp, ebx, edx, ecx, eax
    add esp, 8              ; retire int_no et err_code de la pile
    iret                    ; restaure eip, cs, eflags : le code interrompu reprend

section .data               ; section de données
global isr_stub_table       ; rend la table visible pour idt.c
isr_stub_table:             ; tableau des adresses des 32 stubs
%assign i 0                 ; compteur de vecteur, commence à 0
%rep 32                     ; répète le bloc 32 fois
    dd isr%+i               ; ajoute l'adresse du stub isr<i> (%+ colle "isr" et le numéro)
%assign i i+1               ; passe au vecteur suivant
%endrep                     ; fin de la répétition
