/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scrollback.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 22:39:29 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/19 09:16:29 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/scrollback.h"
#include "../../includes/screens.h"
#include "../../includes/terminal.h"
#include "../../includes/heap.h"
#include "../../includes/bool.h"
#include "../../includes/kernel.h"

static t_scrollback	*scrollback(void)
{
	static t_scrollback	state;

	return (&state);
}

static t_scroll_screen	*current(void)
{
	return (&scrollback()->screens[screens_current()]);
}

static void	blank_indicator(u16 *row)
{
	size_t	x;

	x = VGA_WIDTH - INDICATOR_WIDTH;
	while (x < VGA_WIDTH)
		row[x++] = vga_entry(' ', vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK));
}

static const u16	*history_row(t_scroll_screen *s, size_t index)
{
	size_t	oldest;

	oldest = (s->head + SCROLLBACK_ROWS - s->count) % SCROLLBACK_ROWS;
	return (s->rows + ((oldest + index) % SCROLLBACK_ROWS) * VGA_WIDTH);
}

static void	draw_indicator(size_t offset)
{
	u16		*vga;
	char	text[INDICATOR_WIDTH];
	size_t	i;
	u8		color;

	memset(text, ' ', sizeof(text));
	memcpy(text + 1, "Scroll -", 8);
	i = 9;
	if (offset >= 100)
		text[i++] = '0' + offset / 100;
	if (offset >= 10)
		text[i++] = '0' + (offset / 10) % 10;
	text[i] = '0' + offset % 10;
	vga = vga_buffer_ptr();
	color = vga_entry_color(VGA_COLOR_BLACK, VGA_COLOR_LIGHT_GREY);
	i = 0;
	while (i < INDICATOR_WIDTH)
	{
		vga[VGA_WIDTH - INDICATOR_WIDTH + i] = vga_entry(text[i], color);
		i++;
	}
}

static void	render(t_scroll_screen *s)
{
	u16		*vga;
	u16		*live;
	size_t	r;
	size_t	d;

	vga = vga_buffer_ptr();
	live = scrollback()->live;
	r = 0;
	while (r < VGA_HEIGHT)
	{
		d = s->count - s->offset + r;
		if (d < s->count)
			memcpy(vga + r * VGA_WIDTH, history_row(s, d), VGA_WIDTH * sizeof(u16));
		else
		{
			memcpy(vga + r * VGA_WIDTH, live + (d - s->count) * VGA_WIDTH,
				VGA_WIDTH * sizeof(u16));
			if (d == s->count)
				blank_indicator(vga + r * VGA_WIDTH);
		}
		r++;
	}
	draw_indicator(s->offset);
}

void	scrollback_init(void)
{
	t_scrollback	*sb;
	size_t			i;

	sb = scrollback();
	sb->live = kmalloc(get_heap(), VGA_WIDTH * VGA_HEIGHT * sizeof(u16));
	if (!sb->live)
		return ;
	i = 0;
	while (i < NUM_SCREENS)
	{
		sb->screens[i].rows = kmalloc(get_heap(),
				SCROLLBACK_ROWS * VGA_WIDTH * sizeof(u16));
		if (!sb->screens[i].rows)
			return ;
		i++;
	}
	sb->ready = true;
}

void	scrollback_push(const u16 *row)
{
	t_scrollback	*sb;
	t_scroll_screen	*s;
	u16				*dst;

	sb = scrollback();
	if (!sb->ready)
		return ;
	s = current();
	dst = s->rows + s->head * VGA_WIDTH;
	memcpy(dst, row, VGA_WIDTH * sizeof(u16));
	blank_indicator(dst);
	s->head = (s->head + 1) % SCROLLBACK_ROWS;
	if (s->count < SCROLLBACK_ROWS)
		s->count++;
}

void	scrollback_up(size_t rows)
{
	t_scrollback	*sb;
	t_scroll_screen	*s;

	sb = scrollback();
	if (!sb->ready)
		return ;
	s = current();
	if (s->count == 0)
		return ;
	if (s->offset == 0)
	{
		memcpy(sb->live, vga_buffer_ptr(), VGA_WIDTH * VGA_HEIGHT * sizeof(u16));
		vga_set_cursor(VGA_HEIGHT, 0);
	}
	s->offset += rows;
	if (s->offset > s->count)
		s->offset = s->count;
	render(s);
}

void	scrollback_exit(void)
{
	t_scrollback	*sb;
	t_scroll_screen	*s;
	t_term_state	state;

	sb = scrollback();
	if (!sb->ready)
		return ;
	s = current();
	if (s->offset == 0)
		return ;
	s->offset = 0;
	memcpy(vga_buffer_ptr(), sb->live, VGA_WIDTH * VGA_HEIGHT * sizeof(u16));
	state = terminal_get_state();
	vga_set_cursor(state.row, state.col);
}

void	scrollback_down(size_t rows)
{
	t_scrollback	*sb;
	t_scroll_screen	*s;

	sb = scrollback();
	if (!sb->ready)
		return ;
	s = current();
	if (s->offset == 0)
		return ;
	if (rows >= s->offset)
		scrollback_exit();
	else
	{
		s->offset -= rows;
		render(s);
	}
}
