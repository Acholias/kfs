/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 21:15:11 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/07 23:18:04 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIGNAL_H
# define SIGNAL_H

# include "types.h"
# include "bool.h"

# define SIGNAL_QUEUE_SIZE	32

typedef enum e_signal
{
	SIG_DIVIDE,
	SIG_ILLEGAL,
	SIG_FAULT,
	SIG_BREAKPOINT,
	SIG_KEYBOARD,
	SIG_USER1,
	SIG_USER2,
	SIG_COUNT,
}	t_signal;

typedef struct s_signal_slot
{
	void	(*callback)(t_signal sig);
	u32		count;
}	t_signal_slot;

typedef struct s_signal_queue
{
	t_signal		data[SIGNAL_QUEUE_SIZE];
	volatile u32	head;
	volatile u32	tail;
}	t_signal_queue;

typedef struct s_signal_state
{
	t_signal_slot	slots[SIG_COUNT];
	t_signal_queue	queue;
}	t_signal_state;

void		signal_register(t_signal sig, void (*callback)(t_signal sig));
bool		signal_send(t_signal sig);
bool		signal_tail(t_signal sig);
bool		signal_pending(void);
void		signal_dispatch(void);
u32			signal_get_count(t_signal sig);
const char	*signal_name(t_signal sig);
void		signal_notify_exception(u32 vector);

#endif
