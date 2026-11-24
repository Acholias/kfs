/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   idt.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 10:23:47 by lumugot           #+#    #+#             */
/*   Updated: 2026/11/24 23:08:52 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/idt.h"
#include "../../includes/kernel.h"

static	t_idt_entry	idt[IDT_ENTRIES];
static	t_idt_ptr	idt_ptr;

extern u32	isr_stub_table[IDT_EXCEPTIONS];

void	idt_set_gate(u8 num, u32 handler, u16 selector, u8 flags)
{
	idt[num].base_low = handler & 0xFFFF;
	idt[num].base_high = (handler >> 16) & 0xFFFF;
	idt[num].selector = selector;
	idt[num].zero = 0;
	idt[num].flags = flags;
}

void	idt_init(void)
{
	u32	index;

	ft_memset(idt, 0, sizeof(idt));
	idt_ptr.limit = sizeof(idt) - 1;
	idt_ptr.base = (u32)idt;
	index = 0;
	while (index < IDT_EXCEPTIONS)
	{
		idt_set_gate(index, isr_stub_table[index], IDT_KERNEL_CODE, IDT_GATE_INT32);
		index++;
	}
	idt_flush((u32)&idt_ptr);
}
