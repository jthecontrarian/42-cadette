/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_radix.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: njun-hao <njun-hao@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 15:42:45 by njun-hao          #+#    #+#             */
/*   Updated: 2026/12/20 20:32:12 by njun-hao         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
	Convert int to unsigned int by shifting by adding (-INT_MIN) to x

	-1	0	1
	

		0	1	2


	x = 0
	y = 3

	(unsigned int)-2
*/
static unsigned int	int_to_uint(int x)
{
	return ((unsigned int)x - (unsigned int)INT_MIN);
}

static void	move_false_bits(t_stack *stack, unsigned int bits)
{
	unsigned int	converted;
	unsigned int	size;
	t_list			*ptr;

	ptr = stack->a;
	size = stack->size;
	while (size--)
	{
		converted = int_to_uint(*(int *)ptr->content);
		ptr = ptr->next;
		if (!((converted >> bits) & 1))
			pb(stack);
		else
			ra(stack, 0);
	}
}

/*
	Radix sort

	Algorithm
		Convert all ints to unsigned int
		INT_MIN becomes 0 in unsigned int

		Then sort them using radix sort
		starting from the rightmost bit

		loop through the entire list at most 32 times
*/

t_stack	*radix_sort(t_stack *stack)
{
	unsigned int	bits;

	bits = 0;
	if (stack->size <= 5)
		return (mini_sort(stack), stack);
	else if (stack->size <= 50)
		return (chunk_sort(stack));
	while (bits < (CHAR_BIT * sizeof(unsigned int)) && !sorted(stack->a))
	{
		move_false_bits(stack, bits);
		while (stack->b)
			pa(stack);
		bits++;
	}
	return (stack);
}
