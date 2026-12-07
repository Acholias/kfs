/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   panic.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 12:27:40 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/07 15:07:28 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PANIC_H
# define PANIC_H

# include "types.h"
# include "idt.h"

extern u32	stack_bottom;
extern u32	stack_top;

# define STACK_SAVE_WORDS 32

typedef enum e_panic_level
{
	PANIC_WARNING,
	PANIC_FATAL,
}	t_panic_level;

typedef struct s_saved_stack
{
	u32	words[STACK_SAVE_WORDS];
	u32	base;
	u32	count;
}	t_saved_stack;

void	kpanic(t_panic_level level, const char *msg);
void	kpanic_exception(t_registers *regs, const char *msg);
void	kernel_halt(void) __attribute__((noreturn));

void	registers_print(t_registers *registers);
void	registers_clear(void);
u32		registers_fault_esp(t_registers	*registers);

void	stack_save(u32 esp);
void	stack_print(void);

#endif
