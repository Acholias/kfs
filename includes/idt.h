/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   idt.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 10:16:19 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/11 17:48:28 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef IDT_H
# define IDT_H

# include "types.h"

# define IDT_ENTRIES		256
# define IDT_EXCEPTIONS		32
# define IDT_IRQ_BASE		32
# define IDT_IRQ_COUNT		16
# define IDT_STUBS			(IDT_EXCEPTIONS	+ IDT_IRQ_COUNT)
# define IDT_KERNEL_CODE	0x08
# define IDT_GATE_INT32		0x8E
# define IDT_GATE_USER		0xEE

typedef struct s_idt_entry
{
	u16	base_low;
	u16	selector;
	u8	zero;
	u8	flags;
	u16	base_high;
}	__attribute__((packed)) t_idt_entry;

typedef struct s_idt_ptr
{
	u16	limit;
	u32	base;
}	__attribute__((packed)) t_idt_ptr;

typedef struct s_registers
{
	u16	ds;
	u32	edi, esi, ebp, esp, ebx, edx, ecx, eax;
	u32	int_no, err_code;
	u32	eip, cs, eflags;
}	t_registers;

void	idt_init(void);
void	idt_set_gate(u8 num, u32 handler, u16 selector, u8 flags);
void	idt_flush(u32 idt_ptr_adr);
void	isr_handler(t_registers *regs);

#endif
