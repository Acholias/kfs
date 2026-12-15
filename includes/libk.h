/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libk.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 19:32:13 by lumugot           #+#    #+#             */
/*   Updated: 2026/12/15 10:51:08 by lumugot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBK_H
# define LIBK_H

# include "types.h"
# include "heap.h"

typedef struct	s_list
{
	void			*content;
	struct s_list	*next;
}	t_list;

typedef void	(t_del_fn)(t_heap *heap, void *content);

t_list	*list_new(t_heap *heap, void *content);
int		list_size(t_list *list);
void	list_add_back(t_list **list, t_list *node);
void	list_add_front(t_list **list, t_list *node);
void	list_delone(t_heap *heap, t_list *node, t_del_fn del);
void	list_clear(t_heap *heap, t_list **list, t_del_fn del);

void	*memcpy(void *dest, const void *src, size_t n);
void	*memset(void *s, int c, size_t);
size_t	strlen(const char *str);
int		atoi(const char *str);
int		strcmp(const char *s1, const char *s2);
int		strncmp(const char *s1, const char *s2, size_t len);
void	*memmove(void *dest, const void *src, size_t len);

int		printk(const char *str, ...);

#endif
