/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   memmove.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 19:58:24 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/14 20:56:19 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/libk.h"

void	*memmove(void *dest, const void *src, size_t len)
{
	unsigned char	*s1;
	unsigned char	*s2;
	size_t			index;

	s1 = (unsigned char *)dest;
	s2 = (unsigned char *)src;
	index = 0;
	if (s1 == NULL || s2 == NULL)
		return (dest);
	if (dest > src)
	{
		while (len > 0)
		{
			s1[len] = s2[len];
			len--;
		}
	}
	else
	{
		while (index < len)
		{
			s1[index] = s2[index];
			index++;
		}
	}
	return (dest);
}
