/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/03 21:55:11 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/15 10:55:04 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/kernel.h"

void	invalid_command(const char *cmd)
{
	t_term_state	state;
	u8				old_color;

	state = terminal_get_state();
	old_color = state.color;

	terminal_set_color(VGA_COLOR_DARK_GREY);
	printk("Soliacha: Command not found: %s\n", cmd);
	terminal_set_color(old_color);
}
