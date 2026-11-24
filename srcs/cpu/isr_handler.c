/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   isr_handler.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 23:01:59 by lumugot           #+#    #+#             */
/*   Updated: 2026/11/24 23:17:20 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/idt.h"
#include "../../includes/exceptions.h"

void	isr_handler(t_registers *regs)
{
	switch (regs->int_no)
	{
		case 0:		on_divide_error(regs);			break ;
		case 3:		on_breakpoint(regs);			break ;
		case 6:		on_invalid_opcode(regs);		break ;
		case 8:		on_double_fault(regs);			break ;
		case 13:	on_general_protection(regs);	break ;
		case 14:	on_page_fault(regs);			break ;
		default:	on_unhandled(regs);				break ;
	}
}
