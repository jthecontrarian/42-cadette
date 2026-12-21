/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_mini.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 23:43:20 by jelau             #+#    #+#             */
/*   Updated: 2026/12/18 14:39:45 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
Rotate smallest value of stack a to the top of stack a by the shortest way, 
then pushes it to b.
*/
static void	push_min_to_b(t_stack *stack)
{
	int	min;

	min = ft_lst_min(stack->a);
	while (*((int *)stack->a->content) != min)
	{
		if (ft_lst_istophalf(stack->a, min))
			ra(stack, 0);
		else
			rra(stack, 0);
	}
	pb(stack);
}

/*

	1    1    2    2    3    3
	2    3    1    3    1    2
	3    2    3    1    2    1
	-    rra  sa   rra  ra   ra
	     sa                  sa

*/
static void	sort_three(t_stack *stack)
{
	int	max;

	max = ft_lst_max(stack->a);
	if (*(int *)stack->a->content == max)
		ra(stack, 0);
	else if (*(int *)stack->a->next->content == max)
		rra(stack, 0);
	if (*(int *)stack->a->content > *(int *)stack->a->next->content)
		sa(stack, 0);
}

/*
Special case for stack size 2 to 5
*/
void	mini_sort(t_stack *stack)
{
	int	size;

	size = stack->size;
	if (size < 2 || size > 5 || sorted(stack->a))
		return ;
	if (size == 2)
		sa(stack, 0);
	else if (size == 3)
		sort_three(stack);
	else if (size == 4)
	{
		push_min_to_b(stack);
		sort_three(stack);
		pa(stack);
	}
	else
	{
		push_min_to_b(stack);
		push_min_to_b(stack);
		sort_three(stack);
		pa(stack);
		pa(stack);
	}
}
