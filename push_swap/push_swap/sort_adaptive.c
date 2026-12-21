/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_adaptive.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: njun-hao <njun-hao@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 23:36:04 by njun-hao          #+#    #+#             */
/*   Updated: 2026/12/17 16:32:52 by njun-hao         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
	Low < 0.2 Disorder

	Medium 0.2 <= Disorder < 0.5
	
	High disorder >= 0.5
*/

t_stack	*adaptive_sort(t_stack *stack)
{
	if (stack->disorder < 2000)
		minmax_sort(stack);
	else if (stack->disorder >= 2000 && stack->disorder < 5000)
	{
		if (!chunk_sort(stack))
			return (0);
	}
	else if (stack->disorder >= 5000)
		radix_sort(stack);
	return (stack);
}
