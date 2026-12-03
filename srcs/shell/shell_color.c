/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_color.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/03 21:57:24 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/03 19:23:57 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/kernel.h"

static const char	*color_names[] = {
	"BLACK", "BLUE", "GREEN", "CYAN", "RED", "MAGENTA", "BROWN",
	"LIGHT_GREY", "DARK_GREY", "LIGHT_BLUE", "LIGHT_GREEN",
	"LIGHT_CYAN", "LIGHT_RED2", "LIGHT_MAGENTA", "LIGHT_BROWN", "WHITE"
};

void	display_color_panel(void)
{
	int	index;

	index = 0;
	while (index < COLOR_COUNT)
	{
		printk("%d-\t\t%s\n", index + 1, color_names[index]);
		index++;
	}
	printk("\nSelect number for apply color in terminal:  \n");
	shell_set_awaiting_color(true);
}

static int	parse_choice(const char *str)
{
	int	value;

	if (!*str)
		return (-1);
	value = 0;
	while (*str)
	{
		if (*str < '0' || *str > '9')
			return (-1);
		value = value * 10 + (*str - '0');
		if (value > 1000)
			return (-1);
		str++;
	}
	return (value);
}

void	color_command(void)
{
	t_term_state	state;
	u8				old_color;
	int				index;

	state = terminal_get_state();
	old_color = state.color;
	index = 0;
	while (index < COLOR_COUNT)
	{
		if (index == VGA_COLOR_BLACK)
			terminal_set_color(vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK));
		else
			terminal_set_color(vga_entry_color((enum vga_color)index, VGA_COLOR_BLACK));
		printk("%d-\t\t%s\n", index + 1, color_names[index]);
		index++;
	}
	terminal_set_color(old_color);
	printk("\nEnter number for apply color : ");
	keyboard_set_mode(LINE_COLOR);
}

void	color_apply(const char *input)
{
	int	choice;

	choice = parse_choice(input);
	if (choice < 1 || choice > COLOR_COUNT)
	{
		printk("Invalid color number (1-%d)\n", COLOR_COUNT);
		return ;
	}
	if (choice == 1)
	{
		printk("Seriously !? You want to make the text the same color as the background ? Are you stupid ??\n");
		return ;
	}
	terminal_set_color(vga_entry_color((enum vga_color)(choice - 1), VGA_COLOR_BLACK));
	printk("Color set to: %s\n", color_names[choice - 1]);
}
