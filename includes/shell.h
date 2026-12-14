/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 21:53:17 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/14 11:02:30 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "types.h"
#include "bool.h"

# define COLOR_COUNT	16

// utils.c
int		ft_strncmp(const char *s1, const char *s2, size_t len);
int		ft_atoi(const char *str);
void	print_helper(void);
void	invalid_command(const char *cmd);

//shell_color.c
void	display_color_panel(void);
void	color_command(void);

//shell.c
size_t	get_cmd(const char *cmd);
void	execute_command(const char *cmd);
void	shell_loop(void);
