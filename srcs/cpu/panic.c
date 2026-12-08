/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   panic.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 12:30:20 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/08 18:53:35 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/panic.h"
#include "../../includes/kernel.h"
#include "../../includes/signal.h"

static void	panic_banner(const char *message)
{
	asm volatile ("cli");
	terminal_set_color(vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_RED));
	printk("\n[KERNEL PANIC] %s\n", message);
	terminal_set_color(VGA_COLOR_WHITE);
}

void	kernel_halt(void)
{
	asm volatile (
		"cli\n\t"
		"xor %%eax, %%eax\n\t"
		"xor %%ebx, %%ebx\n\t"
		"xor %%ecx, %%ecx\n\t"
		"xor %%edx, %%edx\n\t"
		"xor %%esi, %%esi\n\t"
		"xor %%edi, %%edi\n\t"
		"xor %%ebp, %%ebp\n\t"
		"1:\n\t"
		"hlt\n\t"
		"jmp 1b"
		: : : "memory");
	__builtin_unreachable();
}

void	kpanic(t_panic_level level, const char *message)
{
	t_term_state	state;
	u8				old_color;
	u32				esp;

	if (level == PANIC_WARNING)
	{
		state = terminal_get_state();
		old_color = state.color;
		terminal_set_color(VGA_COLOR_LIGHT_BROWN);
		printk("[WARNING] %s\n", message);
		terminal_set_color(old_color);
		return ;
	}
	panic_banner(message);
	asm volatile ("mov %%esp, %0" : "=r"(esp));
	printk("Caller EIP=0x%x EBP=0x%x ESP=0x%x\n", (u32)__builtin_return_address(0), (u32)__builtin_frame_address(0), esp);
	stack_save(esp);
	stack_print();
	kernel_halt();
}

void	kpanic_exception(t_registers *regs, const char *message)
{
	signal_notify_exception(regs->int_no);
	panic_banner(message);
	printk("Exception %d, err=0x%x\n", regs->int_no, regs->err_code);
	registers_print(regs);
	stack_save(registers_fault_esp(regs));
	stack_print();
	kernel_halt();
}
