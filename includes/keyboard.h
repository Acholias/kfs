/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keyboard.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/30 16:01:39 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/18 23:05:01 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef KEYBOARD_H
# define KEYBOARD_H

# include "types.h"
# include "bool.h"
# include "scancode_queue.h"
# include "screens.h"


# define GET_LINE_ERROR	-1

# define INPUT_MAX		256

# define SCROLL_STEP	1

# define CTRL_PRESS		0x1D
# define CTRL_RELEASE	0x9D
# define KEY_C			0x2E
# define KEY_L			0x26
# define KEY_T			0x14
# define KEY_B			0x30
# define KEY_TAB		0x0F
# define SHIFT_LEFT		0x2A
# define SHIFT_RIGHT	0x36
# define SHIFT_LEFT_R	0xAA
# define SHIFT_RIGHT_R	0xB6
# define CAPS_LOCK		0x3A
# define ALT_PRESS		0x38
# define ALT_RELEASE	0xB8
# define LEFT_ARROW		0x4B
# define RIGHT_ARROW	0x4D
# define BACKSPACE		'\b'
# define ENTER			0x1C

typedef enum e_layout
{
	LAYOUT_QWERTY,
	LAYOUT_AZERTY,
	LAYOUT_COUNT
}	t_layout;

typedef enum e_kbmod
{
	KB_NORMAL,
	KB_SHIFT,
	KB_ALTGR,
	KB_CTRL,
	KB_MOD_COUNT
}	t_kbmod;

typedef struct s_keymap
{
	const char	*tables[KB_MOD_COUNT];
}	t_keymap;

typedef enum e_line_status
{
	LINE_EDITING,
	LINE_DONE,
	LINE_INTERRUPTED
}	t_line_status;

typedef struct s_input_line
{
	char	buffer[INPUT_MAX];
	size_t	len;
	size_t	cursor;
	size_t	row;
	size_t	start;
}	t_input_line;

typedef struct s_kb_state
{
	t_layout				layout;
	bool					shift;
	bool					caps;
	bool					ctrl;
	bool					alt;
	bool					echo;
	t_input_line			lines[NUM_SCREENS];
	t_scancode_queue		queue;
	volatile t_line_status	status;
}	t_kb_state;

void		keyboard_init(void);
void		keyboard_irq(void);
int			get_line(char *buf, size_t size);
void		keyboard_toggle_layout(void);
void		keyboard_reset_input(void);
int			get_password(char *buffer, size_t size);


#endif
