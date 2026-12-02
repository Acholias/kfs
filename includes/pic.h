/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pic.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:15:22 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/02 11:12:54 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIC_H
# define PIC_H

# include "types.h"

# define PIC1_CMD		0x20
# define PIC1_DATA		0x21
# define PIC2_CMD		0xA0
# define PIC2_DATA		0xA1

# define PIC_INIT		0x11
# define PIC_EOI		0x20
# define PIC1_OFFSET	0x20
# define PIC2_OFFSET	0x28

void	pic_mask(u8 irq);
void	pic_remap(void);
void	pic_unmask(u8 irq);
void	pic_send_eoi(u8 irq);
u16		pic_get_masks(void);

#endif
