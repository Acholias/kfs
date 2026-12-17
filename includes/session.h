/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   session.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:19:20 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/17 11:44:08 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SESSION_H
# define SESSION_H

# include "types.h"
# include "bool.h"

# define SESSION_NAME_MAX	10
# define ROOT_PASSWORD		"404notfound"

typedef struct s_session
{
	char	name[SESSION_NAME_MAX + 1];
	bool	root;
}	t_session;

bool		session_is_root(void);
void		session_set_root(bool root);
const char	*session_name(void);
bool		session_set_name(const char *name);
bool		session_check_password(const char *password);

#endif
