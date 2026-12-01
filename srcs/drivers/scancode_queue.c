/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scancode_queue.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 11:30:13 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/01 11:39:11 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/scancode_queue.h"

bool	scancode_push(t_scancode_queue *queue, u8 scancode)
{
	u32	next;

	next = (queue->head + 1) % QUEUE_SIZE;
	if (next == queue->tail)
		return (false);
	queue->data[queue->head] = scancode;
	asm volatile ("" : : : "memory");
	queue->head = next;
	return (true);
}

bool	scancode_pop(t_scancode_queue *queue, u8 *scancode) 
{
	if (queue->tail == queue->head)
		return (false);
	*scancode = queue->data[queue->tail];
	queue->tail = (queue->tail + 1) % QUEUE_SIZE;
	return (true);
}
