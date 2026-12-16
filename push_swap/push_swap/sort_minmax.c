/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_minmax.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 17:28:30 by jelau             #+#    #+#             */
/*   Updated: 2026/12/16 18:38:16 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
	step 1: use pb to push all to stack b
	step 2: find the biggest number in stack b
	step 3: use rb to rotate stack b till biggest number is at the top
	step 4: use pa to push the biggest number to stack a
	step 5: repeat step 2, 3, and 4
*/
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
				rb(stack);
			else
				rrb(stack);
		}
		pa(stack);
	}
}
