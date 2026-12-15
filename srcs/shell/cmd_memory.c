/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_memory.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:43:04 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/15 10:44:03 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/commands.h"
#include "../../includes/kernel.h"
#include "../../includes/pmm.h"
#include "../../includes/paging.h"
#include "../../includes/heap.h"
#include "../../includes/vmalloc.h"
#include "../../includes/memlayout.h"

void	cmd_pmm(int argc, char **argv)
{
	UNUSED_ARGS;
	print_pmm(get_pmm());
}

void	cmd_paging(int argc, char **argv)
{
	UNUSED_ARGS;
	print_paging(get_paging());
}

void	cmd_heap(int argc, char **argv)
{
	UNUSED_ARGS;
	print_heap(get_heap());
}

void	cmd_memtest(int argc, char **argv)
{
	t_heap	*heap;
	char	*a;
	char	*b;

	UNUSED_ARGS;
	heap = get_heap();
	a = kmalloc(heap, 100);
	b = kmalloc(heap, 5000);
	printk("a=0x%x (size %d) | b=0x%x (size %d)\n",
		(u32)a, ksize(a), (u32)b, ksize(b));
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

void	cmd_vmtest(int argc, char **argv)
{
	t_heap		*vheap;
	t_paging	*pg;
	u32			page;
	u32			stray;
	char		*a;
	char		*b;

	UNUSED_ARGS;
	vheap = get_vheap();
	pg = get_paging();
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

void	cmd_spaces(int argc, char **argv)
{
	t_paging	*pg;
	t_pmm		*pmm;
	u32			frame;

	UNUSED_ARGS;
	pg = get_paging();
	pmm = get_pmm();
	frame = pmm_alloc_frame(pmm);
	printk("kernel  0x%x-0x%x\n", KERNEL_SPACE_START, KERNEL_SPACE_END);
	printk("user    0x%x-0x%x\n", USER_SPACE_START, USER_SPACE_END);
	printk("vmalloc 0x%x-0x%x\n", VMALLOC_START, VMALLOC_END);
	print_page_info(pg, 0x1000000);
	print_page_info(pg, USER_SPACE_START);
	paging_map(pg, pmm, USER_SPACE_START, frame, PAGE_RW);
	print_page_info(pg, USER_SPACE_START);
	paging_unmap(pg, USER_SPACE_START);
	pmm_free_frame(pmm, frame);
	print_page_info(pg, USER_SPACE_START);
}
