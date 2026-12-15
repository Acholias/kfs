/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   session.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:20:49 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/15 10:54:31 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/session.h"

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
