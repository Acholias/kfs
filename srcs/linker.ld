/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   linker.ld                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 15:09:53 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/07 15:10:25 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


ENTRY(_start)

SECTIONS
{
    . = 0x00000800;

    .gdt ALIGN(8) :
    {
        _gdt_start = .;
        . = . + 56;
        _gdt_end = .;
    }

    . = 0x00100000;

    .multiboot BLOCK(4K) : ALIGN(4K)
    {
        *(.multiboot)
    }

    .text BLOCK(4K) : ALIGN(4K)
    {
        *(.text)
        *(.text.*)
    }

    .rodata BLOCK(4K) : ALIGN(4K)
    {
        *(.rodata)
        *(.rodata.*)
    }

    .data BLOCK(4K) : ALIGN(4K)
    {
        *(.data)
        *(.data.*)
    }

    .bss BLOCK(4K) : ALIGN(4K)
    {
        *(COMMON)
        *(.bss)
        *(.bss.*)

        . = ALIGN(16);
        stack_bottom = .;

        . += 16K;

        stack_top = .;
    }

    _kernel_end = .;
}
