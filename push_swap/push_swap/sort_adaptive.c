/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_adaptive.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 23:36:04 by njun-hao          #+#    #+#             */
/*   Updated: 2026/12/16 18:38:34 by jelau            ###   ########.fr       */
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
		chunk_sort(stack);
	else if (stack->disorder >= 5000)
		radix_sort(stack);
	return (stack);
}
