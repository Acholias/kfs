/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exceptions.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 23:02:47 by lumugot           #+#    #+#             */
/*   Updated: 2026/11/24 23:02:55 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXCEPTIONS_H
# define EXCEPTIONS_H

# include "idt.h"

void	on_divide_error(t_registers *regs);			// vecteur 0
void	on_breakpoint(t_registers *regs);			// vecteur 3
void	on_invalid_opcode(t_registers *regs);		// vecteur 6
void	on_double_fault(t_registers *regs);			// vecteur 8
void	on_general_protection(t_registers *regs);	// vecteur 13
void	on_page_fault(t_registers *regs);			// vecteur 14
void	on_unhandled(t_registers *regs);			// tous les autres

#endif
