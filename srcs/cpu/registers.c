/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   registers.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 14:20:07 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/07 14:50:05 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/panic.h"
#include "../../includes/kernel.h"

u32	registers_fault_esp(t_registers *registers)
{
	return ((u32)&registers->eip + 12);
}

void	registers_print(t_registers *registers)
{
	u32	cr0;
	u32	cr2;
	u32	cr3;

	asm volatile ("mov %%cr0, %0" : "=r"(cr0));
	asm volatile ("mov %%cr2, %0" : "=r"(cr2));
	asm volatile ("mov %%cr3, %0" : "=r"(cr3));
	printk("EAX=0x%x EBX=0x%x ECX=0x%x EDX=0x%x\n", registers->eax, registers->ebx, registers->ecx, registers->edx);
	printk("ESI=0x%x EDI=0x%x EBP=0x%x ESP=0x%x\n", registers->esi, registers->edi, registers->ebp, registers_fault_esp(registers));
	printk("EIP=0x%x CS=0x%x DS=0x%x EFLAGS=0x%x\n", registers->eip, registers->cs, registers->ds, registers->eflags);
	printk("CR0=0x%x CR2=0x%x CR3=0x%x\n", cr0, cr2, cr3);
}

void	registers_clear(void)
{
	asm volatile ("xor %%eax, %%eax\n\t"
		"xor %%ebx, %%ebx\n\t"
		"xor %%ecx, %%ecx\n\t"
		"xor %%edx, %%edx\n\t"
		"xor %%esi, %%esi\n\t"
		"xor %%edi, %%edi"
		: : : "eax", "ebx", "ecx", "edx", "esi", "edi");
}
