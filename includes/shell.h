/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 21:53:17 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/17 11:53:51 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SHELL_H
# define SHELL_H

#include "types.h"
#include "bool.h"

# define COLOR_COUNT	16
# define SHELL_MAX_ARGS	16
# define HELP_COLUMN	11

typedef enum e_level
{
	LEVEL_USER,
	LEVEL_ROOT,
}	t_level;

typedef struct s_command
{
	const char	*name;
	const char	*help;
	t_level		level;
	void		(*run)(int argc, char **argv);
}	t_command;

// utils.c
void			print_helper(void);
void			invalid_command(const char *cmd);

//shell_color.c
void			display_color_panel(void);
void			color_command(void);

//shell.c
void			shell_loop(void);
void			execute_command(char *line);
const t_command	*shell_commands(size_t *count);

//login.c
bool	ask_username(const char *question);
void	login(void);

//prompt.c
void	display_prompt(void);

#endif
