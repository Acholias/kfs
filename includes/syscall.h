/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syscall.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 17:48:50 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/11 19:37:05 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SYSCALL_H
# define SYSCALL_H

# include "types.h"
# include "idt.h"

# define SYSCALL_VECTOR		0x80
# define SYSCALL_ERROR		((u32)-1)
# define SYSCALL_WRITE_MAX	4096

typedef enum e_syscall
{
	SYS_NONE,
	SYS_WRITE,
	SYS_RAISE,
	SYS_COUNT,
}	t_syscall;

typedef struct s_syscall_entry
{
	u32	(*handler)(u32 arg1, u32 arg2, u32 arg3);
}	t_syscall_entry;

void	syscall_init(void);
void	syscall_handler(t_registers *regs);

static	__inline__
u32	syscall3(u32 num, u32 arg1, u32	arg2, u32 arg3)
{
	u32	ret;

	asm volatile ("int $0x80"
				: "=a"(ret)
				: "a"(num), "b"(arg1), "c"(arg2), "d"(arg3)
				: "memory");
	return (ret);
}

#endif
