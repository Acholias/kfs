/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   session.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:19:20 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/15 10:21:37 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SESSION_H
# define SESSION_H

# include "types.h"
# include "bool.h"

typedef struct s_session
{
	bool	root;
}	t_session;

bool	session_is_root(void);
void	session_set_root(bool root);

#endif
