/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   login.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 11:27:13 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/17 11:53:06 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/shell.h"
#include "../../includes/kernel.h"
#include "../../includes/session.h"
#include "../../includes/keyboard.h"

bool	ask_username(const char *question)
{
	char	name[32];

	while (1)
	{
		printk("%s", question);
		if (get_line(name, sizeof(name)) == GET_LINE_ERROR)
			return (false);
		if (session_set_name(name))
			return (true);
		printk("Invalid username (1-%d chars: letters, digits, _ ; not 'root')\n",
			SESSION_NAME_MAX);
	}
}

void	login(void)
{
	printk("\nWelcome to Soliacha. Please register.\n");
	while (!ask_username("Username: "))
		continue ;
	printk("Welcome, %s.\n", session_name());
}
