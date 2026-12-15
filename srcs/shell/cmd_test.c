/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_test.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:43:31 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/15 10:44:08 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/commands.h"
#include "../../includes/kernel.h"
#include "../../includes/keyboard.h"
#include "../../includes/signal.h"
#include "../../includes/syscall.h"

static void	signal_test_callback(t_signal sig)
{
	printk("[callback] %s received\n", signal_name(sig));
}

void	cmd_signal(int argc, char **argv)
{
	UNUSED_ARGS;
	signal_register(SIG_USER1, signal_test_callback);
	signal_register(SIG_USER2, signal_test_callback);
	signal_register(SIG_BREAKPOINT, signal_test_callback);
	signal_register(SIG_DIVIDE, signal_test_callback);
	printk("send SIG_USER1 (immediate):\n");
	signal_send(SIG_USER1);
	printk("schedule SIG_USER2 twice, nothing delivered yet\n");
	signal_tail(SIG_USER2);
	signal_tail(SIG_USER2);
	printk("dispatch:\n");
	signal_dispatch();
	printk("keyboard events so far: %d\n", signal_get_count(SIG_KEYBOARD));
}

void	cmd_syscall(int argc, char **argv)
{
	const char	*msg;
	u32			ret;

	UNUSED_ARGS;
	msg = "hello from int 0x80\n";
	ret = syscall3(SYS_WRITE, 1, (u32)msg, strlen(msg));
	printk("write returned %d\n", ret);
	ret = syscall3(SYS_RAISE, SIG_USER1, 0, 0);
	printk("raise returned %d\n", ret);
	ret = syscall3(99, 0, 0, 0);
	printk("syscall 99 returned %d\n", ret);
}

void	cmd_getline(int argc, char **argv)
{
	char	input[INPUT_MAX];
	int		len;

	UNUSED_ARGS;
	printk("Type something: ");
	len = get_line(input, sizeof(input));
	if (len == GET_LINE_ERROR)
		return ;
	printk("get_line returned %d chars: \"%s\"\n", len, input);
}
