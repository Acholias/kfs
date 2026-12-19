/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keyboard.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 15:38:23 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/18 23:09:55 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/keyboard.h"
#include "../../includes/terminal.h"
#include "../../includes/screens.h"
#include "../../includes/kernel.h"
#include "../../includes/io.h"
#include "../../includes/pic.h"
#include "../../includes/irq.h"
#include "../../includes/signal.h"
#include "../../includes/scrollback.h"

static const char	qwerty_normal[128] = {
	0,27,'1','2','3','4','5','6','7','8',
	'9','0','-','=','\b','\t',
	'q','w','e','r','t','y','u','i','o','p',
	'[',']',0,0,
	'a','s','d','f','g','h','j','k','l',';',
	'\'','`',0,'\\','z','x','c','v','b','n',
	'm',',','.','/',0,'*',0,' ',0,0
};

static const char	qwerty_shift[128] = {
	0, 27, '!', '@', '#', '$', '%', '^', '&', '*',
	'(', ')', '_', '+', '\b', '\t',
	'Q','W','E','R','T','Y','U','I','O','P',
	'{','}',0,0,
	'A','S','D','F','G','H','J','K','L',':',
	'"','~',0,'|','Z','X','C','V','B','N',
	'M','<','>','?',0,'*',0,' '
};

static const char	azerty_normal[128] = {
	0, 27, '&', '\x82', '"', '\'', '(', '-', '\x8A', '_',
	'\x87', '\x85', ')', '=', '\b', '\t',
	'a', 'z', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p',
	'^', '$', 0, 0,
	'q', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', 'm',
	'\x97', '\xFD', 0, '*', 'w', 'x', 'c', 'v', 'b', 'n',
	',', ';', ':', '!', 0, '*', 0, ' ', 0, 0
};

static const char	azerty_shift[128] = {
	0, 27, '1', '2', '3', '4', '5', '6', '7', '8',
	'9', '0', '\xF8', '+', '\b', '\t',
	'A', 'Z', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P',
	'^', '$', 0, 0,
	'Q', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', 'M',
	'%', '\xFD', 0, '*', 'W', 'X', 'C', 'V', 'B', 'N',
	'?', '.', '/', '\xA7', 0, '*', 0, ' '
};

static const t_keymap	keymaps[LAYOUT_COUNT] = {
	[LAYOUT_QWERTY] = {.tables = {qwerty_normal, qwerty_shift, NULL, NULL}},
	[LAYOUT_AZERTY] = {.tables = {azerty_normal, azerty_shift, NULL, NULL}},
};

static t_kb_state	kb = {
	.layout = LAYOUT_AZERTY,
	.echo = true
};

static t_input_line	*current_line(void)
{
	return (&kb.lines[screens_current()]);
}

static void	line_reset(t_input_line *line)
{
	memset(line->buffer, 0, sizeof(line->buffer));
	line->len = 0;
	line->cursor = 0;
	line->row = 0;
	line->start = 0;
}

static void	pos_step(size_t *row, size_t *col)
{
	(*col)++;
	if (*col >= terminal_row_width(*row))
	{
		*col = 0;
		(*row)++;
	}
}

static void	line_pos(t_input_line *line, size_t index, size_t *row, size_t *col)
{
	size_t	i;

	*row = line->row;
	*col = line->start;
	i = 0;
	while (i < index)
	{
		pos_step(row, col);
		i++;
	}
}

static void	line_sync(t_input_line *line)
{
	t_term_state	state;

	if (line->len > 0)
		return ;
	state = terminal_get_state();
	line->row = state.row;
	line->start = state.col;
	line->cursor = 0;
}

static void	line_fit(t_input_line *line)
{
	size_t	row;
	size_t	col;

	line_pos(line, line->len, &row, &col);
	while (row >= VGA_HEIGHT && line->row > 0)
	{
		terminal_scroll();
		line->row--;
		row--;
	}
}

static void	cursor_move(t_input_line *line, size_t new_cursor)
{
	t_term_state	state;
	size_t			row;
	size_t			col;

	line->cursor = new_cursor;
	line_pos(line, new_cursor, &row, &col);
	state = terminal_get_state();
	state.row = row;
	state.col = col;
	terminal_set_state(state);
	vga_set_cursor(row, col);
}

static void	line_redraw(t_input_line *line, size_t from)
{
	t_term_state	state;
	size_t			row;
	size_t			col;
	size_t			i;
	char			c;

	state = terminal_get_state();
	line_pos(line, from, &row, &col);
	i = from;
	while (i <= line->len && row < VGA_HEIGHT)
	{
		c = ' ';
		if (i < line->len)
			c = kb.echo ? line->buffer[i] : '*';
		terminal_putentry(c, state.color, col, row);
		pos_step(&row, &col);
		i++;
	}
	cursor_move(line, line->cursor);
}

static void	line_insert(t_input_line *line, char c)
{
	if (line->len >= INPUT_MAX - 1)
		return ;
	line_sync(line);
	memmove(line->buffer + line->cursor + 1, line->buffer + line->cursor,
		line->len - line->cursor + 1);
	line->buffer[line->cursor] = c;
	line->len++;
	line->cursor++;
	line_fit(line);
	line_redraw(line, line->cursor - 1);
}

static void	line_backspace(t_input_line *line)
{
	if (line->cursor == 0)
		return ;
	memmove(line->buffer + line->cursor - 1, line->buffer + line->cursor,
		line->len - line->cursor + 1);
	line->cursor--;
	line->len--;
	line_redraw(line, line->cursor);
}

void	keyboard_reset_input(void)
{
	line_reset(current_line());
}

void	keyboard_toggle_layout(void)
{
	t_term_state	state;
	u8				old_color;

	state = terminal_get_state();
	old_color = state.color;
	kb.layout = (kb.layout == LAYOUT_QWERTY) ? LAYOUT_AZERTY : LAYOUT_QWERTY;
	terminal_set_color(VGA_COLOR_LIGHT_BLUE);
	printk("\n\n[Keyboard Language] -> %s \n\n",
		kb.layout == LAYOUT_QWERTY ? "QWERTY" : "AZERTY");
	terminal_set_color(old_color);
	keyboard_reset_input();
	display_prompt();
}

void	keyboard_irq(void)
{
	scancode_push(&kb.queue, inb(0x60));
	signal_tail(SIG_KEYBOARD);
}

void	keyboard_init(void)
{
	size_t	i;

	i = 0;
	while (i < NUM_SCREENS)
		line_reset(&kb.lines[i++]);
	while (inb(0x64) & 1)
		inb(0x60);
	pic_unmask(IRQ_KEYBOARD);
}

static char	scancode_to_char(u8 scancode)
{
	t_kbmod		mod;
	const char	*table;

	mod = kb.shift ? KB_SHIFT : KB_NORMAL;
	table = keymaps[kb.layout].tables[mod];
	if (!table)
		table = keymaps[kb.layout].tables[KB_NORMAL];
	return (table[scancode]);
}

static void	handle_regular_char(char c)
{
	if ((unsigned char)c < ' ')
		return ;
	if (kb.caps && c >= 'a' && c <= 'z')
		c -= 32;
	line_insert(current_line(), c);
}

static void	handle_enter(void)
{
	t_input_line	*line;
	t_term_state	state;

	line = current_line();
	line_sync(line);
	cursor_move(line, line->len);
	state = terminal_get_state();
	if (state.col != 0 || state.row == line->row)
		terminal_putchar('\n');
	kb.status = LINE_DONE;
}

static void	process_scancode(u8 scancode)
{
	char	c;

	if (scancode == ENTER)
	{
		handle_enter();
		return ;
	}
	c = scancode_to_char(scancode);
	if (c == BACKSPACE)
		line_backspace(current_line());
	else if (c)
		handle_regular_char(c);
}

static void	arrow_handler(u8 scancode)
{
	t_input_line	*line;

	line = current_line();
	if (scancode == LEFT_ARROW && line->cursor > 0)
		cursor_move(line, line->cursor - 1);
	else if (scancode == RIGHT_ARROW && line->cursor < line->len)
		cursor_move(line, line->cursor + 1);
}

static void	handle_ctrl_c(void)
{
	t_input_line	*line;

	line = current_line();
	line_sync(line);
	cursor_move(line, line->len);
	terminal_putchar('^');
	terminal_putchar('C');
	terminal_putchar('\n');
	kb.status = LINE_INTERRUPTED;
}

static void	handle_ctrl_l(void)
{
	terminal_clear_screen();
	display_prompt();
	keyboard_reset_input();
}

static void	screen_previous(void)
{
	size_t	current;

	current = screens_current();
	if (current == 0)
		screens_switch(NUM_SCREENS - 1);
	else
		screens_switch(current - 1);
}

static void	screen_next(void)
{
	screens_switch((screens_current() + 1) % NUM_SCREENS);
}

static bool	handle_scroll_key(u8 scancode)
{
	size_t	rows;

	if (!kb.ctrl || (scancode != KEY_T && scancode != KEY_B))
		return (false);
	rows = kb.shift ? SCROLLBACK_ROWS : SCROLL_STEP;
	if (scancode == KEY_T)
		scrollback_up(rows);
	else
		scrollback_down(rows);
	return (true);
}

static bool	update_modifiers(u8 scancode)
{
	if (scancode == ALT_PRESS)
		kb.alt = true;
	else if (scancode == ALT_RELEASE)
		kb.alt = false;
	else if (scancode == CTRL_PRESS)
		kb.ctrl = true;
	else if (scancode == CTRL_RELEASE)
		kb.ctrl = false;
	else if (scancode == SHIFT_LEFT || scancode == SHIFT_RIGHT)
		kb.shift = true;
	else if (scancode == SHIFT_LEFT_R || scancode == SHIFT_RIGHT_R)
		kb.shift = false;
	else if (scancode == CAPS_LOCK)
		kb.caps = !kb.caps;
	else
		return (false);
	return (true);
}

static bool	handle_shortcut(u8 scancode)
{
	if (kb.ctrl && scancode == KEY_C)
		handle_ctrl_c();
	else if (!kb.echo)
		return (false);
	else if (kb.alt && scancode == LEFT_ARROW)
		screen_previous();
	else if (kb.alt && scancode == RIGHT_ARROW)
		screen_next();
	else if (kb.shift && scancode == KEY_TAB)
		keyboard_toggle_layout();
	else if (kb.ctrl && scancode == KEY_L)
		handle_ctrl_l();
	else
		return (false);
	return (true);
}

static void	handle_scancode(u8 scancode)
{
	if (update_modifiers(scancode))
		return ;
	if (scancode & 0x80)
		return ;
	if (handle_scroll_key(scancode))
		return ;
	scrollback_exit();
	if (handle_shortcut(scancode))
		return ;
	if (scancode == LEFT_ARROW || scancode == RIGHT_ARROW)
		arrow_handler(scancode);
	else if (scancode < 128 && !kb.ctrl)
		process_scancode(scancode);
}

static void	keyboard_step(void)
{
	u8	scancode;

	asm volatile ("cli" : : : "memory");
	if (signal_pending())
	{
		asm volatile ("sti" : : : "memory");
		signal_dispatch();
	}
	else if (scancode_pop(&kb.queue, &scancode))
	{
		asm volatile ("sti" : : : "memory");
		handle_scancode(scancode);
	}
	else
		asm volatile ("sti\n\thlt" : : : "memory");
}

static int	read_line(char *buf, size_t size, bool echo)
{
	t_input_line	*line;
	size_t			len;
	int				result;

	if (!buf || size == 0)
		return (GET_LINE_ERROR);
	kb.echo = echo;
	kb.status = LINE_EDITING;
	while (kb.status == LINE_EDITING)
		keyboard_step();
	kb.echo = true;
	result = GET_LINE_ERROR;
	if (kb.status == LINE_DONE)
	{
		line = current_line();
		len = line->len;
		if (len > size - 1)
			len = size - 1;
		memcpy(buf, line->buffer, len);
		buf[len] = '\0';
		result = (int)len;
	}
	keyboard_reset_input();
	return (result);
}

int	get_line(char *buf, size_t size)
{
	return (read_line(buf, size, true));
}

int	get_password(char *buf, size_t size)
{
	return (read_line(buf, size, false));
}
