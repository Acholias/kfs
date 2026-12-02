/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   irq.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:04:41 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/02 11:13:29 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef IRQ_H
# define IRQ_H

# include "idt.h"

# define IRQ_KEYBOARD	1

void	irq_handler(t_registers	*registers);
u32		irq_get_count(u8 irq);

#endif
