/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:24:10 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/17 11:54:19 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/shell.h"
#include "../../includes/commands.h"

static const t_command	commands[] = {
	{"help",		"list the commands",				LEVEL_USER, cmd_help},
	{"clear",		"clear the screen",					LEVEL_USER, cmd_clear},
	{"color",		"change the terminal color",		LEVEL_USER, cmd_color},
	{"root",		"switch to root",					LEVEL_USER, cmd_root},
	{"user",		"leave root",						LEVEL_USER, cmd_user},
	{"name",		"change your name",					LEVEL_USER, cmd_name},
	{"whoami",		"print the current user",			LEVEL_USER, cmd_whoami},
	{"--halt",		"stop the cpu",						LEVEL_ROOT, cmd_halt},
	{"--reboot",	"reboot the machine",				LEVEL_ROOT, cmd_reboot},
	{"--exit",		"exit the kernel",					LEVEL_ROOT, cmd_exit},
	{"--stack",		"print the stack",					LEVEL_ROOT, cmd_stack},
	{"--gdt",		"print the gdt",					LEVEL_ROOT, cmd_gdt},
	{"--pmm",		"print physical memory",			LEVEL_ROOT, cmd_pmm},
	{"--paging",	"print paging state",				LEVEL_ROOT, cmd_paging},
	{"--heap",		"print heap state",					LEVEL_ROOT, cmd_heap},
	{"--memtest",	"test kmalloc / kfree",				LEVEL_ROOT, cmd_memtest},
	{"--vmtest",	"test vmalloc / vfree",				LEVEL_ROOT, cmd_vmtest},
	{"--spaces",	"test kernel / user spaces",		LEVEL_ROOT, cmd_spaces},
	{"--pic",		"print pic state",					LEVEL_ROOT, cmd_pic},
	{"--signal",	"test signals",						LEVEL_ROOT, cmd_signal},
	{"--syscall",	"test int 0x80",					LEVEL_ROOT, cmd_syscall},
	{"--getline",	"test get_line",					LEVEL_ROOT, cmd_getline},
	{"--int3",		"trigger a breakpoint",				LEVEL_ROOT, cmd_int3},
	{"--div0",		"trigger a division by zero",		LEVEL_ROOT, cmd_div0},
	{"--pf",		"trigger a page fault",				LEVEL_ROOT, cmd_pf},
	{"--panic",		"trigger a kernel panic",			LEVEL_ROOT, cmd_panic},
};

const t_command	*shell_commands(size_t *count)
{
	*count = sizeof(commands) / sizeof(commands[0]);
	return (commands);
}
