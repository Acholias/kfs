/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_session.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:42:45 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/17 11:53:30 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/commands.h"
#include "../../includes/kernel.h"
#include "../../includes/keyboard.h"
#include "../../includes/session.h"
#include "../../includes/shell.h"

void	cmd_root(int argc, char **argv)
{
	char	password[64];
	int		tries;

	UNUSED_ARGS;
	if (session_is_root())
	{
		printk("already root\n");
		return ;
	}
	tries = 0;
	while (tries < ROOT_MAX_TRIES)
	{
		printk("Password: ");
		if (get_password(password, sizeof(password)) == GET_LINE_ERROR)
			return ;
		if (session_check_password(password))
		{
			memset(password, 0, sizeof(password));
			session_set_root(true);
			printk("you are now root\n");
			return ;
		}
		memset(password, 0, sizeof(password));
		if (++tries < ROOT_MAX_TRIES)
			printk("Sorry, try again.\n");
	}
	printk("root: %d incorrect password attempts\n", ROOT_MAX_TRIES);
}

void	cmd_user(int argc, char **argv)
{
	UNUSED_ARGS;
	session_set_root(false);
	printk("you are now a regular user\n");
}

void	cmd_name(int argc, char **argv)
{
	UNUSED_ARGS;
	printk("current name: %s\n", session_name());
	if (ask_username("replace old name by: "))
		printk("name changed to %s\n", session_name());
}

void	cmd_whoami(int argc, char **argv)
{
	UNUSED_ARGS;
	printk("%s (%s)\n", session_name(), session_is_root() ? "root" : "user");
}
