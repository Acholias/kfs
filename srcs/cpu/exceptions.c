/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exceptions.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 23:03:49 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/07 23:18:11 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/kernel.h"
#include "../../includes/exceptions.h"
#include "../../includes/panic.h"
#include "../../includes/idt.h"
#include "../../includes/signal.h"

static const char	*exception_names[IDT_EXCEPTIONS] = {
	"Division By Zero", "Debug", "Non Maskable Interrupt", "Breakpoint",
	"Overflow", "Bound Range Exceeded", "Invalid Opcode",
	"Device Not Available", "Double Fault", "Coprocessor Segment Overrun",
	"Invalid TSS", "Segment Not Present", "Stack Fault",
	"General Protection Fault", "Page Fault", "Reserved",
	"x87 Floating-Point", "Alignment Check", "Machine Check",
	"SIMD Floating-Point", "Virtualization", "Control Protection",
	"Reserved", "Reserved", "Reserved", "Reserved", "Reserved",
	"Reserved", "Reserved", "Reserved", "Security", "Reserved"
};

void	on_divide_error(t_registers *regs)
{
	kpanic_exception(regs, "Division By Zero");
}

void	on_breakpoint(t_registers *regs)
{
	if (!signal_send(SIG_BREAKPOINT))
		printk("[INT 3] Breakpoint at EIP=0x%x\n", regs->eip);
}

void	on_invalid_opcode(t_registers *regs)
{
	kpanic_exception(regs, "Invalid Opcode");
}

void	on_double_fault(t_registers *regs)
{
	kpanic_exception(regs, "Double Fault");
}

void	on_general_protection(t_registers *regs)
{
	if (regs->err_code & 2)
		printk("\nIDT entry %d is invalid or missing\n", regs->err_code >> 3);
	kpanic_exception(regs, "General Protection Fault");
}

void	on_page_fault(t_registers *regs)
{
	u32	cr2;

	asm volatile ("mov %%cr2, %0" : "=r"(cr2));
	printk("\nFaulting address (CR2): 0x%x\n", cr2);
	printk("Cause: %s, %s, %s mode\n",
		(regs->err_code & 1) ? "protection violation" : "page not present",
		(regs->err_code & 2) ? "write" : "read",
		(regs->err_code & 4) ? "user" : "kernel");
	kpanic_exception(regs, "Page Fault");
}

void	on_unhandled(t_registers *regs)
{
	if (regs->int_no < IDT_EXCEPTIONS)
		kpanic_exception(regs, exception_names[regs->int_no]);
	else
		kpanic_exception(regs, "Unknown interrupt");
}
