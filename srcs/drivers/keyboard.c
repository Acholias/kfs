/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keyboard.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 15:38:23 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/02 10:34:13 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/keyboard.h"
#include "../../includes/terminal.h"
#include "../../includes/screens.h"
#include "../../includes/kernel.h"
#include "../../includes/io.h"
#include "../../includes/pic.h"
#include "../../includes/irq.h"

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
	.input_end = PROMPT_LENGTH
};

size_t	keyboard_get_input_end(void)
{
	return (kb.input_end);
}

void	keyboard_set_input_end(size_t val)
{
	kb.input_end = val;
}

void	keyboard_reset_input(void)
{
	ft_memset(kb.input_buffer, 0, sizeof(kb.input_buffer));
	kb.input_len = 0;
	kb.input_end = PROMPT_LENGTH;
}

const char	*keyboard_get_input_buffer(void)
{
	return (kb.input_buffer);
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
}

void	keyboard_init(void)
{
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

static void	handle_backspace(void)
{
	t_term_state	state;

	state = terminal_get_state();
	if (state.col > PROMPT_LENGTH)
	{
		--kb.input_len;
		kb.input_buffer[kb.input_len] = 0;
		--state.col;
		terminal_putentry(' ', state.color, state.col, state.row);
		terminal_set_state(state);
		vga_set_cursor(state.row, state.col);
		if (state.col < kb.input_end)
			kb.input_end = state.col;
	}
}

static void	handle_regular_char(char c)
{
	t_term_state	state;

	if (kb.caps && c >= 'a' && c <= 'z')
		c -= 32;
	kb.input_buffer[kb.input_len++] = c;
	kb.input_buffer[kb.input_len] = 0;
	terminal_putchar(c);
	state = terminal_get_state();
	if (state.col > kb.input_end)
		kb.input_end = state.col;
}

static void	handle_enter(void)
{
	terminal_putchar('\n');
	if (shell_is_awaiting_color())
		color_command(kb.input_buffer);
	else
		execute_command(kb.input_buffer);
	keyboard_reset_input();
	display_prompt();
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
		handle_backspace();
	else if (c)
		handle_regular_char(c);
}

static void	arrow_handler(u8 scancode)
{
	t_term_state	state;

	state = terminal_get_state();
	if (scancode == LEFT_ARROW && state.col > PROMPT_LENGTH)
	{
		state.col--;
		terminal_set_state(state);
		vga_set_cursor(state.row, state.col);
	}
	else if (scancode == RIGHT_ARROW && state.col < kb.input_end
		&& state.col < VGA_WIDTH - 1)
	{
		state.col++;
		terminal_set_state(state);
		vga_set_cursor(state.row, state.col);
	}
}

static void	handle_ctrl_c(void)
{
	t_term_state	state;

	state = terminal_get_state();
	terminal_putentry('^', state.color, state.col, state.row);
	terminal_putentry('C', state.color, state.col + 1, state.row);
	state.col = 0;
	state.row++;
	terminal_set_state(state);
	if (state.row >= VGA_HEIGHT)
		terminal_scroll();
	keyboard_reset_input();
	display_prompt();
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
	if (kb.alt && scancode == LEFT_ARROW)
		screen_previous();
	else if (kb.alt && scancode == RIGHT_ARROW)
		screen_next();
	else if (kb.shift && scancode == KEY_TAB)
		keyboard_toggle_layout();
	else if (kb.ctrl && scancode == KEY_C)
		handle_ctrl_c();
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
	if (handle_shortcut(scancode))
		return ;
	if (scancode == LEFT_ARROW || scancode == RIGHT_ARROW)
		arrow_handler(scancode);
	else if (scancode < 128 && !kb.ctrl)
		process_scancode(scancode);
}

static u8	wait_scancode(void)
{
	u8	scancode;

	while (1)
	{
		asm volatile ("cli");
		if (scancode_pop(&kb.queue, &scancode))
		{
			asm volatile ("sti");
			return (scancode);
		}
		asm volatile ("sti\n\thlt");
	}
}

void	keyboard_handler_loop(void)
{
	while (1)
		handle_scancode(wait_scancode());
}
