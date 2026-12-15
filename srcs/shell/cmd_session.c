/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_session.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:42:45 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/15 11:31:55 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/commands.h"
#include "../../includes/kernel.h"
#include "../../includes/session.h"

void	cmd_root(int argc, char **argv)
{
	UNUSED_ARGS;
	if (session_is_root())
	{
		printk("already root\n");
		return ;
	}
	session_set_root(true);
	printk("you are now root\n");
}

void	cmd_user(int argc, char **argv)
{
	UNUSED_ARGS;
	session_set_root(false);
	printk("you are now a regular user\n");
}
