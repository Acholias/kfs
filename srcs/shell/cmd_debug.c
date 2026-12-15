/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_debug.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:43:17 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/15 10:44:01 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../../includes/commands.h"
#include "../../includes/kernel.h"
#include "../../includes/gdt.h"
#include "../../includes/pic.h"
#include "../../includes/irq.h"
#include "../../includes/heap.h"

void	cmd_stack(int argc, char **argv)
{
	t_term_state	state;

	UNUSED_ARGS;
	state = terminal_get_state();
	terminal_set_color(VGA_COLOR_WHITE);
	print_stack();
	terminal_set_color(state.color);
}

void	cmd_gdt(int argc, char **argv)
{
	t_term_state	state;

	UNUSED_ARGS;
	state = terminal_get_state();
	terminal_set_color(VGA_COLOR_WHITE);
	print_gdt();
	terminal_set_color(state.color);
}

void	cmd_pic(int argc, char **argv)
{
	u16	masks;

	UNUSED_ARGS;
	masks = pic_get_masks();
	printk("PIC master mask: 0x%x (attendu 0xfd)\n", masks & 0xFF);
	printk("PIC slave  mask: 0x%x (attendu 0xff)\n", masks >> 8);
	printk("IRQ1 recues: %d\n", irq_get_count(IRQ_KEYBOARD));
}

void	cmd_int3(int argc, char **argv)
{
	UNUSED_ARGS;
	asm volatile ("int $3");
}

void	cmd_div0(int argc, char **argv)
{
	UNUSED_ARGS;
	asm volatile ("xor %%edx, %%edx\n\t"
		"mov $1, %%eax\n\t"
		"xor %%ecx, %%ecx\n\t"
		"div %%ecx"
		: : : "eax", "ecx", "edx");
}

void	cmd_pf(int argc, char **argv)
{
	volatile u32	value;

	UNUSED_ARGS;
	value = *(volatile u32 *)0xE0000000;
	(void)value;
}

void	cmd_panic(int argc, char **argv)
{
	t_heap	*heap;
	char	*a;

	UNUSED_ARGS;
	heap = get_heap();
	a = kmalloc(heap, 16);
	((t_block_header *)a)[-1].size = 0xFFFFFF;
	kmalloc(heap, 16);
}
