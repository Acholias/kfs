/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_save.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 14:34:12 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/07 15:07:17 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/kernel.h"
#include "../../includes/panic.h"

static t_saved_stack	saved;

void	stack_save(u32 esp)
{
	u32	*src;

	esp &= ~3u;
	saved.base = esp;
	saved.count = 0;
	if (esp < (u32)&stack_bottom || esp >= (u32)&stack_top)
		return ;
	src = (u32 *)esp;
	while (saved.count < STACK_SAVE_WORDS
		&& (u32)(src + saved.count) < (u32)&stack_top)
	{
		saved.words[saved.count] = src[saved.count];
		saved.count++;
	}
}

void	stack_print(void)
{
	u32	i;

	if (saved.count == 0)
	{
		printk("Stack: ESP 0x%x is outside the kernel stack, nothing saved\n",
			saved.base);
		return ;
	}
	printk("Stack saved from ESP=0x%x (%d words):\n", saved.base, saved.count);
	i = 0;
	while (i < saved.count)
	{
		if (i % 4 == 0)
			printk("0x%x:", saved.base + i * 4);
		printk(" 0x%x", saved.words[i]);
		i++;
		if (i % 4 == 0 || i == saved.count)
			printk("\n");
	}
}
