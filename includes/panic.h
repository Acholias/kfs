/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   panic.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 12:27:40 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/04 11:04:58 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PANIC_H
# define PANIC_H

# include "types.h"
# include "idt.h"

typedef enum e_panic_level
{
	PANIC_WARNING,
	PANIC_FATAL,
}	t_panic_level;

void	kpanic(t_panic_level level, const char *message);

void	registers_print(t_registers *registers);
void	registers_clear(void);

void	stack_save(u32 esp);
void	stack_print(void);

#endif
