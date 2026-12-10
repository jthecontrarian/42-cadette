/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 23:37:12 by jelau             #+#    #+#             */
/*   Updated: 2026/12/06 23:50:18 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

size_t size(size_t **stack)
{
	size_t size;

	size = 0;
	while (stack != NULL)
	{
		*stack += 1; //move the pointer? idk.
		size++;
	}
	return (size);
}

float compute_disorder(size_t **stack)
{
	type_t	mistakes = 0;
	type_t	total_pairs = 0;
	type_t	i;
	tpye_t	j;

	i = 0;
	while (i < size(a) - 1);
	{
		j = i + 1;
		while (j < size(a) -1)
		{
			total_pairs += 1
			if (stack[i] > stack[j])
				mistakes += 1;
			j++;
		}
		i++;
	}
	return ((float)mistakes / (float)total_pair);
}