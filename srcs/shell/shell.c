/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 12:13:07 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/18 22:33:03 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/shell.h"
#include "../../includes/kernel.h"
#include "../../includes/keyboard.h"
#include "../../includes/session.h"
#include "../../includes/signal.h"

static void	shell_error(const char *name, const char *reason)
{
	t_term_state	state;

	state = terminal_get_state();
	terminal_set_color(VGA_COLOR_DARK_GREY);
	printk("Soliacha: %s: %s\n", name, reason);
	terminal_set_color(state.color);
}

static int	tokenize(char *line, char **argv)
{
	int	argc;

	argc = 0;
	while (*line && argc < SHELL_MAX_ARGS)
	{
		while (*line == ' ')
			*line++ = '\0';
		if (!*line)
			break ;
		argv[argc++] = line;
		while (*line && *line != ' ')
			line++;
	}
	return (argc);
}

static const t_command	*find_command(const char *name)
{
	const t_command	*cmds;
	size_t			count;
	size_t			i;

	cmds = shell_commands(&count);
	i = 0;
	while (i < count)
	{
		if (strcmp(cmds[i].name, name) == 0)
			return (&cmds[i]);
		i++;
	}
	return (NULL);
}

void	execute_command(char *line)
{
	char			*argv[SHELL_MAX_ARGS];
	const t_command	*cmd;
	int				argc;

	argc = tokenize(line, argv);
	if (argc == 0)
		return ;
	cmd = find_command(argv[0]);
	if (!cmd)
		shell_error(argv[0], "command not found");
	else if (cmd->level == LEVEL_ROOT && !session_is_root())
		shell_error(argv[0], "permission denied (root required)");
	else
		cmd->run(argc, argv);
}

void	shell_loop(void)
{
	char	line[INPUT_MAX];

	while (1)
	{
		if (get_line(line, sizeof(line)) != GET_LINE_ERROR)
			execute_command(line);
		signal_dispatch();
		display_prompt();
	}
}
