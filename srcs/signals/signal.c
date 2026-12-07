/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 21:23:08 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/07 23:18:09 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/kernel.h"
#include "../../includes/signal.h"

static t_signal_state	state;

static const char	*names[SIG_COUNT] = {
	"SIG_DIVIDE", "SIG_ILLEGAL", "SIG_FAULT", "SIG_BREAKPOINT",
	"SIG_KEYBOARD", "SIG_USER1", "SIG_USER2"
};

static u32	irq_save(void)
{
	u32	flags;
	
	asm volatile ("pushf\n\tpop %0\n\tcli" : "=r"(flags) : : "memory");
	return (flags);
}

static void	irq_restore(u32 flags)
{
	asm volatile ("push %0\n\tpopf" : : "r"(flags) : "memory", "cc");
}

static bool	is_valid(t_signal signal)
{
	return ((u32)signal < SIG_COUNT);
}

void	signal_register(t_signal signal, void (*callback)(t_signal sig))
{
	if (!is_valid(signal))
		return ;
	state.slots[signal].callback = callback;
}

static bool	signal_run(t_signal signal)
{
	state.slots[signal].count++;
	if (!state.slots[signal].callback)
		return (false);
	state.slots[signal].callback(signal);
	return (true);
}

bool	signal_send(t_signal signal)
{
	if (!is_valid(signal))
		return (false);
	return (signal_run(signal));
}

bool	signal_tail(t_signal signal)
{
	u32		flags;
	u32		next;
	bool	queued;

	if (!is_valid(signal))
		return (false);
	flags = irq_save();
	next = (state.queue.head + 1) % SIGNAL_QUEUE_SIZE;
	queued = (next != state.queue.tail);
	if (queued)
	{
		state.queue.data[state.queue.head] = signal;
		state.queue.head = next;
	}
	irq_restore(flags);
	return (queued);
}

static bool	queue_pop(t_signal *signal)
{
	u32		flags;
	bool	found;

	flags = irq_save();
	found = (state.queue.tail != state.queue.head);
	if (found)
	{
		*signal = state.queue.data[state.queue.tail];
		state.queue.tail = (state.queue.tail + 1) % SIGNAL_QUEUE_SIZE;
	}
	irq_restore(flags);
	return (found);
}

bool	signal_pending(void)
{
	return (state.queue.tail != state.queue.head);
}

void	signal_dispatch(void)
{
	t_signal	signal;
	u32			index;

	index = SIGNAL_QUEUE_SIZE;
	while (index > 0 && queue_pop(&signal))
	{
		signal_run(signal);
		index--;
	}
}

u32	signal_get_count(t_signal signal)
{
	if (!is_valid(signal))
		return (0);
	return (state.slots[signal].count);
}

const char	*signal_name(t_signal signal)
{
	if (!is_valid(signal))
		return ("SIG_UNKNOWN");
	return (names[signal]);
}

void	signal_notify_exception(u32 vec)
{
	switch (vec)
	{
		case 0:		signal_send(SIG_DIVIDE);	break;
		case 6:		signal_send(SIG_ILLEGAL);	break;
		case 13:
		case 14:	signal_send(SIG_FAULT);		break;
	
		default:								break;
	}
}
