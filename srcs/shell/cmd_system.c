/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_system.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:42:29 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/17 11:40:31 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/commands.h"
#include "../../includes/shell.h"
#include "../../includes/kernel.h"
#include "../../includes/panic.h"
#include "../../includes/io.h"
#include "../../includes/session.h"

static void	print_command(const t_command *cmd, bool all)
{
	size_t	len;

	printk("%s", cmd->name);
	len = strlen(cmd->name);
	while (len++ < HELP_COLUMN)
		terminal_putchar(' ');
	printk("- %s", cmd->help);
	if (all && cmd->level == LEVEL_ROOT)
		printk(" [root]");
	printk("\n");
}

static bool	is_listed(const t_command *cmd, bool all)
{
	if (all)
		return (true);
	if (session_is_root())
		return (cmd->level == LEVEL_ROOT);
	return (cmd->level == LEVEL_USER);
}

static void	print_footer(const t_command *cmds, size_t count, bool all)
{
	size_t	i;

	if (all)
		return ;
	if (!session_is_root())
	{
		printk("Privileged commands need root. Try 'root', or 'help all'.\n");
		return ;
	}
	printk("User commands:");
	i = 0;
	while (i < count)
	{
		if (cmds[i].level == LEVEL_USER)
			printk(" %s", cmds[i].name);
		i++;
	}
	printk("\n");
}

void	cmd_help(int argc, char **argv)
{
	t_term_state	state;
	const t_command	*cmds;
	size_t			count;
	size_t			i;
	bool			all;

	all = (argc > 1 && strcmp(argv[1], "all") == 0);
	state = terminal_get_state();
	cmds = shell_commands(&count);
	terminal_set_color(VGA_COLOR_LIGHT_BROWN);
	printk("%s commands:\n", all ? "All" : (session_is_root() ? "Root" : "User"));
	i = 0;
	while (i < count)
	{
		if (is_listed(&cmds[i], all))
			print_command(&cmds[i], all);
		i++;
	}
	print_footer(cmds, count, all);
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
