/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 10:25:12 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/15 10:30:02 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COMMANDS_H
# define COMMANDS_H

# define UNUSED_ARGS	(void)argc; (void)argv

void	cmd_help(int argc, char **argv);
void	cmd_clear(int argc, char **argv);
void	cmd_halt(int argc, char **argv);
void	cmd_reboot(int argc, char **argv);
void	cmd_exit(int argc, char **argv);

void	cmd_color(int argc, char **argv);

void	cmd_root(int argc, char **argv);
void	cmd_user(int argc, char **argv);

void	cmd_pmm(int argc, char **argv);
void	cmd_paging(int argc, char **argv);
void	cmd_heap(int argc, char **argv);
void	cmd_memtest(int argc, char **argv);
void	cmd_vmtest(int argc, char **argv);
void	cmd_spaces(int argc, char **argv);

void	cmd_stack(int argc, char **argv);
void	cmd_gdt(int argc, char **argv);
void	cmd_pic(int argc, char **argv);
void	cmd_int3(int argc, char **argv);
void	cmd_div0(int argc, char **argv);
void	cmd_pf(int argc, char **argv);
void	cmd_panic(int argc, char **argv);

void	cmd_signal(int argc, char **argv);
void	cmd_syscall(int argc, char **argv);
void	cmd_getline(int argc, char **argv);

#endif
