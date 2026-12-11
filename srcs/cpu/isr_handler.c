/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   isr_handler.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 23:01:59 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/11 18:14:12 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/idt.h"
#include "../../includes/exceptions.h"
#include "../../includes/irq.h"
#include "../../includes/syscall.h"

void	isr_handler(t_registers *regs)
{
	if (regs->int_no >= IDT_IRQ_BASE
		&& regs->int_no < IDT_IRQ_BASE + IDT_IRQ_COUNT)
	{
		irq_handler(regs);
		return ;
	}
	switch (regs->int_no)
	{
		case 0:					on_divide_error(regs);			break ;
		case 3:					on_breakpoint(regs);			break ;
		case 6:					on_invalid_opcode(regs);		break ;
		case 8:					on_double_fault(regs);			break ;
		case 13:				on_general_protection(regs);	break ;
		case 14:				on_page_fault(regs);			break ;
		case SYSCALL_VECTOR:	syscall_handler(regs);			break;
		default:				on_unhandled(regs);				break ;
	}
}
