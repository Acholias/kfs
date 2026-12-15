/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_system.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:42:29 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/15 10:44:07 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/commands.h"
#include "../../includes/shell.h"
#include "../../includes/kernel.h"
#include "../../includes/panic.h"
#include "../../includes/io.h"

static void	print_command(const t_command *cmd)
{
	size_t	len;

	printk("%s", cmd->name);
	len = strlen(cmd->name);
	while (len++ < HELP_COLUMN)
		terminal_putchar(' ');
	printk("- %s", cmd->help);
	if (cmd->level == LEVEL_ROOT)
		printk(" [root]");
	printk("\n");
}

void	cmd_help(int argc, char **argv)
{
	t_term_state	state;
	const t_command	*cmds;
	size_t			count;
	size_t			i;

	UNUSED_ARGS;
	state = terminal_get_state();
	cmds = shell_commands(&count);
	terminal_set_color(VGA_COLOR_LIGHT_BROWN);
	printk("Commands:\n");
	i = 0;
	while (i < count)
		print_command(&cmds[i++]);
	terminal_set_color(state.color);
}

void	cmd_clear(int argc, char **argv)
{
	UNUSED_ARGS;
	terminal_clear_screen();
}

void	cmd_halt(int argc, char **argv)
{
	UNUSED_ARGS;
	kernel_halt();
}

void	cmd_reboot(int argc, char **argv)
{
	UNUSED_ARGS;
	registers_clear();
	outb(0x64, 0xFE);
}

void	cmd_exit(int argc, char **argv)
{
	UNUSED_ARGS;
	registers_clear();
	outw(0x604, 0x2000);
}
