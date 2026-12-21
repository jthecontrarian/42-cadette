/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 17:29:25 by jelau             #+#    #+#             */
/*   Updated: 2026/12/18 13:59:40 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
Returns the maximum of a linked list where its content are int.
*/
int	ft_lst_max(t_list *lst)
{
	int	max;

	max = *((int *)lst->content);
	while (lst != NULL)
	{
		if (*((int *)lst->content) > max)
			max = *((int *)lst->content);
		lst = lst->next;
	}
	return (max);
}

/*
Returns the minimum of a linked list where its content are int.
*/
int	ft_lst_min(t_list *lst)
{
	int	min;

	min = *((int *)lst->content);
	while (lst != NULL)
	{
		if (*((int *)lst->content) < min)
			min = *((int *)lst->content);
		lst = lst->next;
	}
	return (min);
}

/*
Returns 1 if the value is on the first half of lst (middle included), 
otherwise returns 0
*/
int	ft_lst_istophalf(t_list *lst, int value)
{
	int		i;

	i = 0;
	while (*(int *)lst->content != value)
	{
		lst = lst->next;
		i++;
	}
	return (i <= (int)ft_lstsize(lst) / 2);
}

/*
returns 1 if linked list where its content is int is sorted from smallest 
number to biggest number, 0 otherwise 
*/
int	sorted(t_list *lst)
{
	while (lst && lst->next)
	{
		if (*(int *)lst->content > *(int *)lst->next->content)
			return (0);
		lst = lst->next;
	}
	return (1);
}
