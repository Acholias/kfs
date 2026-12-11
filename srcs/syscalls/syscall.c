/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syscall.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 17:56:20 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/11 19:38:47 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/syscall.h"
#include "../../includes/signal.h"
#include "../../includes/panic.h"
#include "../../includes/terminal.h"

extern void	syscall_stub(void);

static u32	syscall_write(u32 fd, u32 buffer, u32 len)
{
	if (fd != 1 || buffer == 0 || len > SYSCALL_WRITE_MAX)
		return (SYSCALL_ERROR);
	terminal_write((const char *)buffer, len);
	return (len);
}

static u32	syscall_raise(u32 signal, u32 unused1, u32 unused2)
{
	(void)unused1;
	(void)unused2;

	if (!signal_tail((t_signal)signal))
		return (0);
	return (0);
}

static const t_syscall_entry	syscall_table[SYS_COUNT] = {
	[SYS_WRITE] = {syscall_write},
	[SYS_RAISE] = {syscall_raise},
};

void	syscall_init(void)
{
	idt_set_gate(SYSCALL_VECTOR, (u32)syscall_stub, IDT_KERNEL_CODE, IDT_GATE_USER);
}

void	syscall_handler(t_registers *regs)
{
	u32	num;

	num = regs->eax;
	if (num == SYS_NONE || num >= SYS_COUNT || !syscall_table[num].handler)
	{
		kpanic(PANIC_WARNING, "syscall : unknown number");
		regs->eax = SYSCALL_ERROR;
		return ;
	}
	regs->eax= syscall_table[num].handler(regs->ebx, regs->ecx, regs->edx);
}
