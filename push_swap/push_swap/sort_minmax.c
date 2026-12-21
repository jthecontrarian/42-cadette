/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_minmax.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 17:28:30 by jelau             #+#    #+#             */
/*   Updated: 2026/12/18 14:39:31 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stack	*minmax_sort(t_stack *stack)
{
	int		max;

	if (stack->size <= 5)
		return (mini_sort(stack), stack);
	if (!index_stack_a(stack))
		return (0);
	push_to_b(stack, 2);
	while (stack->b != NULL)
	{
		max = ft_lst_max(stack->b);
		while (*((int *)stack->b->content) != max)
		{
			if (ft_lst_istophalf(stack->b, max))
				rb(stack, 0);
			else
				rrb(stack, 0);
		}
		pa(stack);
	}
	return (stack);
}

/*
//	step 1: use pb to push all to stack b
//	step 2: find the biggest number in stack b
//	step 3: use rb to rotate stack b till biggest number is at the top
//	step 4: use pa to push the biggest number to stack a
//	step 5: repeat step 2, 3, and 4

void	minmax_sort(t_stack *stack)
{
	int	max;

	while (stack->a != NULL)
		pb(stack);
	while (stack->b != NULL)
	{
		max = ft_lst_max(stack->b);
		while (*((int *)stack->b->content) != max)
		{
			if (ft_lst_istophalf(stack->b, max))
				rb(stack, 0);
			else
				rrb(stack, 0);
		}
		pa(stack);
	}
}
*/