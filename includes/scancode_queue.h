/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scancode_queue.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 11:26:10 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/01 11:29:51 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCANCODE_QUEUE
# define SCANCODE_QUEUE

# include "types.h"
# include "bool.h"

# define QUEUE_SIZE	64

typedef struct s_scancode_queue
{
	u32				data[QUEUE_SIZE];
	volatile u32	head;
	volatile u32	tail;
}	t_scancode_queue;

bool	scancode_push(t_scancode_queue *queue, u8 scancode);
bool	scancode_pop(t_scancode_queue *queue, u8 *scancode);

#endif
