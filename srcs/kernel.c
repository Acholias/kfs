/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kernel.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/24 20:11:04 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/18 23:10:31 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/kernel.h"
#include "../includes/multiboot.h"
#include "../includes/gdt.h"
#include "../includes/idt.h"
#include "../includes/pic.h"
#include "../includes/pmm.h"
#include "../includes/paging.h"
#include "../includes/heap.h"
#include "../includes/memlayout.h"
#include "../includes/syscall.h"
#include "../includes/scrollback.h"

extern u32	_kernel_end;

void	need_help(void)
{
	terminal_set_color(VGA_COLOR_LIGHT_BROWN);
	printk("If you don't know what to write, try 'help'\n");
	terminal_set_color(VGA_COLOR_LIGHT_RED2);
}

static void	init_cpu(void)
{
	gdt_init();
	idt_init();
	syscall_init();
	pic_remap();
}

static void	init_display(void)
{
	terminal_initialize();
	screens_init();
	need_help();
}

static void	init_memory(t_multiboot_info *mbi)
{
	t_pmm	*pmm;

	pmm = get_pmm();
	pmm_init(pmm, mbi, (u32)&_kernel_end);
	paging_init(get_paging(), pmm);
	paging_enable(get_paging());
	printk("[Paging] Activate !\n");
	heap_init(get_heap(), pmm, KHEAP_START);
	printk("[Heap] Initialized at 0x%x !\n", KHEAP_START);
	heap_init_virtual(get_vheap(), pmm, get_paging(), VMALLOC_START, VMALLOC_END);
	printk("[VHeap] Initialized at 0x%x !\n", VMALLOC_START);
}

void	kernel_main(u32 magic, t_multiboot_info *mbi)
{
	if (magic != MULTIBOOT_MAGIC)
		asm volatile ("cli\n\thlt");
	init_cpu();
	init_display();
	init_memory(mbi);
	scrollback_init();
	keyboard_init();
	login();
	display_prompt();
	shell_loop();
}
