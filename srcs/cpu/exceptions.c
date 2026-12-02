/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exceptions.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 23:03:49 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/02 10:59:39 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/kernel.h"
#include "../../includes/exceptions.h"
#include "../../includes/panic.h"
#include "../../includes/idt.h"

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

static void	exception_fatal(t_registers *regs, const char *name)
{
	printk("\nException %d: %s\n", regs->int_no, name);
	printk("err=0x%x eip=0x%x cs=0x%x eflags=0x%x\n",
		regs->err_code, regs->eip, regs->cs, regs->eflags);
	kpanic(PANIC_FATAL, "unrecoverable CPU exception");
}

void	on_divide_error(t_registers *regs)
{
	exception_fatal(regs, "Division By Zero");
}

void	on_breakpoint(t_registers *regs)
{
	printk("[INT 3] Breakpoint at EIP=0x%x\n", regs->eip);
}

void	on_invalid_opcode(t_registers *regs)
{
	exception_fatal(regs, "Invalid Opcode");
}

void	on_double_fault(t_registers *regs)
{
	exception_fatal(regs, "Double Fault");
}

void	on_general_protection(t_registers *regs)
{
	if (regs->err_code & 2)
		printk("\nIDT entry %d is invalid or missing\n", regs->err_code >> 3);
	exception_fatal(regs, "General Protection Fault");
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
	exception_fatal(regs, "Page Fault");
}

void	on_unhandled(t_registers *regs)
{
	if (regs->int_no < IDT_EXCEPTIONS)
		exception_fatal(regs, exception_names[regs->int_no]);
	else
		exception_fatal(regs, "Unknown interrupt");
}
