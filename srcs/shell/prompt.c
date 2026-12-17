/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 11:32:22 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/17 11:32:41 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/terminal.h"
#include "../../includes/screens.h"
#include "../../includes/session.h"
#include "../../includes/kernel.h"

void	display_prompt(void)
{
	t_term_state	state;
	bool			root;

	state = terminal_get_state();
	root = session_is_root();
	terminal_set_color(VGA_COLOR_LIGHT_GREY);
	printk("Soliacha (");
	terminal_set_color(root ? VGA_COLOR_LIGHT_RED2 : VGA_COLOR_LIGHT_CYAN);
	printk("%s", root ? "root" : session_name());
	terminal_set_color(VGA_COLOR_LIGHT_GREY);
	printk(") -> ");
	terminal_set_color(state.color);
	screens_draw_index();
}
