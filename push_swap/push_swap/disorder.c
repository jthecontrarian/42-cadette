/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:09:04 by jelau             #+#    #+#             */
/*   Updated: 2026/12/16 18:37:43 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
	function compute_disorder(stack a):
		mistakes = 0
		total_pairs = 0
		for i from 0 to size(a)-1:
			for j from i+1 to size(a)-1:
				total_pairs += 1
				if a[i] > a[j]:
					mistakes += 1
		return mistakes / total_pairs


	5 4 3 2 1
	= 4 + 3 + 2 + 1
	= 10 pairs

	total_pairs	= [(size) * (size + 1)] / 2;
	mistakes has the potential to be same as total_pairs
		\	worst case scenario
	
	total_pairs & mistakes largest possible
		 =	[(2^32 - 1) * (2^32 - 1 + 1)] / 2
		 =	9.22... * 10^18
	unsigned long long can store this much

	Diving total_pairs and mistakes in half to prevent the number
	from becoming too large.

	Why * 10000, cause we need 4 digits at least
	(1 * 10000) / 2 = 5000 = 50.00%
*/
static void	calculate_mistakes_pairs(
		t_stack	*stack,
		size_t *mistakes,
		size_t *total_pairs)
{
	t_list	*i;
	t_list	*j;

	i = stack->a;
	*mistakes = 0;
	*total_pairs = 0;
	while (i)
	{
		j = i->next;
		while (j)
		{
			(*total_pairs)++;
			*mistakes += *(int *)i->content > *(int *)j->content;
			j = j->next;
		}
		i = i->next;
	}
}

void	assign_disorder(t_stack *stack)
{
	size_t	mistakes;
	size_t	total_pairs;

	mistakes = 0;
	total_pairs = 0;
	calculate_mistakes_pairs(stack, &mistakes, &total_pairs);
	if (total_pairs == 0)
		return ;
	while (mistakes > (SIZE_MAX / 10000))
	{
		mistakes /= 10;
		total_pairs /= 10;
	}
	stack->disorder = (mistakes * 10000) / total_pairs;
}
