/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 12:13:07 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/13 19:02:46 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/kernel.h"
#include "../../includes/io.h"
#include "../../includes/gdt.h"
#include "../../includes/paging.h"
#include "../../includes/vmalloc.h"
#include "../../includes/memlayout.h"
#include "../../includes/irq.h"
#include "../../includes/pic.h"
#include "../../includes/panic.h"
#include "../../includes/signal.h"
#include "../../includes/syscall.h"

static bool	awaiting_color = false;

bool	shell_is_awaiting_color(void)
{
	return (awaiting_color);
}

void	shell_set_awaiting_color(bool value)
{
	awaiting_color = value;
}

size_t	get_cmd(const char *cmd)
{
	size_t	index = 0;

	while (cmd[index] && cmd[index] != ' ')
		index++;
	return (index);
}

static void	signal_test_callback(t_signal sig)
{
	printk("[callback] %s received\n", signal_name(sig));
}

static void	cmd_signal(void)
{
	signal_register(SIG_USER1, signal_test_callback);
	signal_register(SIG_USER2, signal_test_callback);
	signal_register(SIG_BREAKPOINT, signal_test_callback);
	signal_register(SIG_DIVIDE, signal_test_callback);
	printk("send SIG_USER1 (immediate):\n");
	signal_send(SIG_USER1);
	printk("schedule SIG_USER2 twice, nothing delivered yet\n");
	signal_tail(SIG_USER2);
	signal_tail(SIG_USER2);
	printk("dispatch:\n");
	signal_dispatch();
	printk("keyboard events so far: %d\n", signal_get_count(SIG_KEYBOARD));
}

static void	cmd_syscall(void)
{
	const char	*msg;
	u32			ret;

	msg = "hello from int 0x80\n";
	ret = syscall3(SYS_WRITE, 1, (u32)msg, ft_strlen(msg));
	printk("write returned %d\n", ret);
	ret = syscall3(SYS_RAISE, SIG_USER1, 0, 0);
	printk("raise returned %d\n", ret);
	ret = syscall3(99, 0, 0, 0);
	printk("syscall 99 returned %d\n", ret);
}

static void	cmd_getline(void)
{
	char	input[64];
	int		len;

	printk("Type something: ");
	len = get_line(input, sizeof(input));
	if (len == GET_LINE_ERROR)
		return ;
	printk("get_line returned %d chars: \"%s\"\n", len, input);
}

void	shell_loop(void)
{
	char	line[INPUT_MAX];

	while (1)
	{
		if (get_line(line, sizeof(line)) != GET_LINE_ERROR)
			execute_command(line);
		display_prompt();
	}
}

void	execute_command(const char *cmd)
{
	t_term_state	state = terminal_get_state();
	u8				old_color = state.color;
	size_t			len;

	if (!cmd || !*cmd)
		return ;
		
	len = get_cmd(cmd);
	if (len == 6 && ft_strncmp(cmd,	"--help", 6) == 0)
		print_helper();

	else if ((len == 5 && ft_strncmp(cmd, "clear", 5) == 0) || (len == 1 && ft_strncmp(cmd, "c", len) == 0))
		terminal_clear_screen();

	else if (len == 6 && ft_strncmp(cmd, "reboot", 6) == 0)
	{
		registers_clear();
		outb(0x64, 0xFE);
	}

	else if (len == 4 && ft_strncmp(cmd, "halt", 4) == 0)
		kernel_halt();
	
	else if (len == 4 && ft_strncmp(cmd, "exit", 4) == 0)
	{
		registers_clear();
		outw(0x604, 0x2000);
	}

	else if (len == 3 && ft_strncmp(cmd, "gdt", 3) == 0)
	{
		terminal_set_color(VGA_COLOR_WHITE);
		print_gdt();
		terminal_set_color(old_color);
	}

	else if (len == 5 && ft_strncmp(cmd, "stack", 5) == 0)
	{
		terminal_set_color(VGA_COLOR_WHITE);
		print_stack();
		terminal_set_color(old_color);
	}

	else if (len == 7 && ft_strncmp(cmd, "--color", len) == 0)
		color_command();

	else if (len == 5 && ft_strncmp(cmd, "--pmm", 5) == 0)
		print_pmm(get_pmm());

	else if (len == 8 && ft_strncmp(cmd, "--paging", 8) == 0)
		print_paging(get_paging());

	else if (len == 6 && ft_strncmp(cmd, "--heap", 6) == 0)
		print_heap(get_heap());

	else if (len == 7 && ft_strncmp(cmd, "--panic", 7) == 0)
	{
		t_heap	*heap = get_heap();
		char	*a = kmalloc(heap, 16);

		((t_block_header *)a)[-1].size = 0xFFFFFF;
		kmalloc(heap, 16);
	}

	else if (len == 9 && ft_strncmp(cmd, "--memtest", 9) == 0)
	{
		t_heap	*heap = get_heap();
		char	*a = kmalloc(heap, 100);
		char	*b = kmalloc(heap, 5000);

		printk("a=0x%x (size %d) | b=0x%x (size %d)\n",	(u32)a, ksize(a), (u32)b, ksize(b));
		print_heap(heap);
		kfree(heap, a);
		kfree(heap, b);
		print_heap(heap);
	
		printk("--- tests de protection ---\n");
		kfree(heap, a);
		kfree(heap, b);
		kfree(heap, (void *)0x1234);
		kfree(heap, NULL);
	}

	else if (len == 8 && ft_strncmp(cmd, "--vmtest", 8) == 0)
	{
		t_heap		*vheap = get_vheap();
		t_paging	*pg = get_paging();
		u32			page;
		u32			stray;
		char		*a;
		char		*b;

		a = vmalloc(vheap, 4000);
		stray = pmm_alloc_frame(get_pmm());
		b = vmalloc(vheap, 5000);
		printk("a=0x%x (size %d) | b=0x%x (size %d)\n",
			(u32)a, vsize(a), (u32)b, vsize(b));
		page = vheap->start;
		while (page < vheap->mapped_end)
		{
			print_page_info(pg, page);
			page += FRAME_SIZE;
		}
		vfree(vheap, a);
		vfree(vheap, b);
		pmm_free_frame(get_pmm(), stray);
		print_heap(vheap);
	}

	else if (len == 8 && ft_strncmp(cmd, "--spaces", 8) == 0)
	{
		t_paging	*pg = get_paging();
		t_pmm		*pmm = get_pmm();
		u32			frame = pmm_alloc_frame(pmm);

		printk("kernel 0x%x-0x%x | user 0x%x-0x%x | vmalloc 0x%x-0x%x\n",
			KERNEL_SPACE_START, KERNEL_SPACE_END, USER_SPACE_START,
			USER_SPACE_END, VMALLOC_START, VMALLOC_END);
		print_page_info(pg, 0x1000000);
		print_page_info(pg, USER_SPACE_START);
		paging_map(pg, pmm, USER_SPACE_START, frame, PAGE_RW);
		print_page_info(pg, USER_SPACE_START);
		paging_unmap(pg, USER_SPACE_START);
		pmm_free_frame(pmm, frame);
		print_page_info(pg, USER_SPACE_START);
	}

	else if (len == 6 && ft_strncmp(cmd, "--int3", 6) == 0)
		asm volatile ("int $3");

	else if (len == 6 && ft_strncmp(cmd, "--div0", 6) == 0)
		asm volatile ("xor %%edx, %%edx\n\t"
			"mov $1, %%eax\n\t"
			"xor %%ecx, %%ecx\n\t"
			"div %%ecx"
			: : : "eax", "ecx", "edx");

	else if (len == 4 && ft_strncmp(cmd, "--pf", 4) == 0)
	{
		volatile u32	value;

		value = *(volatile u32 *)0xE0000000;
		(void)value;
	}

	else if (len == 5 && ft_strncmp(cmd, "--pic", 5) == 0)
	{
		u16	masks;

		masks = pic_get_masks();
		printk("PIC master mask: 0x%x (attendu 0xfd)\n", masks & 0xFF);
		printk("PIC slave  mask: 0x%x (attendu 0xff)\n", masks >> 8);
		printk("IRQ1 recues: %d\n", irq_get_count(IRQ_KEYBOARD));
	}

	else if (len == 8 && ft_strncmp(cmd, "--signal", 8) == 0)
		cmd_signal();

	else if (len == 9 && ft_strncmp(cmd, "--syscall", 9) == 0)
		cmd_syscall();

	else if (len == 9 && ft_strncmp(cmd, "--getline", 9) == 0)
		cmd_getline();

	else
		invalid_command(cmd);
}
