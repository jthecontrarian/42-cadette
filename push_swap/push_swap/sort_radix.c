/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_radix.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 15:42:45 by njun-hao          #+#    #+#             */
/*   Updated: 2026/12/16 18:12:58 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
Convert int to unsigned int by shifting by adding (-INT_MIN) to x
*/
static unsigned int	int_to_uint(int x)
{
	return ((unsigned int)x - (unsigned int)INT_MIN);
}

/*
	Radix sort

	Algorithm
		Convert all ints to unsigned int
		INT_MIN becomes 0 in unsigned int

		Then sort them using radix sort
		starting from the rightmost bit

		loop through the entire list 8 times
*/
t_stack	*radix_sort(t_stack *stack)
{
	unsigned int	bits;
	unsigned int	converted;
	unsigned int	size;
	t_list			*sa_p;

	bits = 0;
	while (bits < 32 && !sorted(stack->a))
	{
		sa_p = stack->a;
		size = stack->size;
		while (size--)
		{
			converted = int_to_uint(*(int *)sa_p->content);
			sa_p = sa_p->next;
			if (!((converted >> bits) & 1))
				pb(stack);
			else
				ra(stack);
		}
		while (stack->b)
			pa(stack);
		bits++;
	}
	return (stack);
}
