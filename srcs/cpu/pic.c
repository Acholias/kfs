/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pic.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:16:37 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/02 11:21:39 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/pic.h"
#include "../../includes/io.h"

static void	io_wait(void)
{
	outb(0x80, 0);
}

void	pic_mask(u8 irq)
{
	u16	port;

	port = (irq < 8) ? PIC1_DATA : PIC2_DATA;
	outb(port, inb(port) | (1 << (irq % 8)));
}

void	pic_remap(void)
{
	outb(PIC1_CMD, PIC_INIT);
	io_wait();
	outb(PIC2_CMD, PIC_INIT);
	io_wait();
	outb(PIC1_DATA, PIC1_OFFSET);
	io_wait();
	outb(PIC2_DATA, PIC2_OFFSET);
	io_wait();
	outb(PIC1_DATA, 0x04);
	io_wait();
	outb(PIC2_DATA, 0x02);
	io_wait();
	outb(PIC1_DATA, 0x01);
	io_wait();
	outb(PIC2_DATA, 0x01);
	io_wait();
	outb(PIC1_DATA, 0xFF);
	outb(PIC2_DATA, 0xFF);
}

void	pic_unmask(u8 irq)
{
	u16	port;
	u8	line;

	if (irq < 8)
	{
		port = PIC1_DATA;
		line = irq;
	}
	else
	{
		port = PIC2_DATA;
		line = irq - 8;
		pic_unmask(2);
	}
	outb(port, inb(port) & ~(1 << line));
}

void	pic_send_eoi(u8 irq)
{
	if (irq >= 8)
		outb(PIC2_CMD, PIC_EOI);
	outb(PIC1_CMD, PIC_EOI);
}

u16	pic_get_masks(void)
{
	return ((inb(PIC2_DATA) << 8) | inb(PIC1_DATA));
}
