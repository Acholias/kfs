/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   session.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:20:49 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/17 11:22:28 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/session.h"
#include "../../includes/libk.h"

static t_session	*session(void)
{
	static t_session	state;

	return (&state);
}

bool	session_is_root(void)
{
	return (session()->root);
}

void	session_set_root(bool root)
{
	session()->root = root;
}

const char	*session_name(void)
{
	return (session()->name);
}

static bool	is_name_char(char c)
{
	return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
				|| (c >= '0' && c <= '9') || c == '_');
}

static bool	name_is_valid(const char *name)
{
	size_t	len;
	size_t	i;

	len = strlen(name);
	if (len == 0 || len > SESSION_NAME_MAX || strcmp(name, "root") == 0)
		return (false);
	i = 0;
	while (i < len)
	{
		if (!is_name_char(name[i]))
			return (false);
		i++;
	}
	return (true);
}

bool	session_set_name(const char *name)
{
	if (!name_is_valid(name))
		return (false);
	memcpy(session()->name, name, strlen(name) + 1);
	return (true);
}

bool	session_check_password(const char *password)
{
	return (strcmp(password, ROOT_PASSWORD) == 0);
}
