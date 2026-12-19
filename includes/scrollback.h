/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scrollback.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 22:36:22 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/18 23:06:57 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCROLLBACK_H
# define SCROLLBACK_H

# include "types.h"
# include "screens.h"

# define SCROLLBACK_ROWS	200
# define INDICATOR_WIDTH	13

void	scrollback_init(void);
void	scrollback_push(const u16 *row);
void	scrollback_up(size_t rows);
void	scrollback_down(size_t rows);
void	scrollback_exit(void);

typedef struct s_scroll_screen
{
	u16		*rows;
	size_t	count;
	size_t	head;
	size_t	offset;
}	t_scroll_screen;

typedef struct s_scrollback
{
	t_scroll_screen	screens[NUM_SCREENS];
	u16				*live;
	bool			ready;
}	t_scrollback;

#endif
