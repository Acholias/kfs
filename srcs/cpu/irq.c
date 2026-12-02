/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   irq.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:05:46 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/02 11:14:40 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/irq.h"
#include "../../includes/pic.h"
#include "../../includes/keyboard.h"

static volatile	u32	irq_counts[IDT_IRQ_COUNT];

void	irq_handler(t_registers *registers)
{
	u8	irq;

	irq = registers->int_no - IDT_IRQ_BASE;
	if (irq == IRQ_KEYBOARD)
		keyboard_irq();
	pic_send_eoi(irq);
}

u32	irq_get_count(u8 irq)
{
	return (irq_counts[irq]);
}
