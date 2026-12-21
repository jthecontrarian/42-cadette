/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: njun-hao <njun-hao@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 22:15:08 by njun-hao          #+#    #+#             */
/*   Updated: 2026/12/16 22:21:17 by njun-hao         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
Returns the floored square root of nb. Returns 0 only when nb is 0.
*/
size_t	ft_sqrt(size_t nb)
{
	size_t	left;
	size_t	mid;
	size_t	right;

	left = 1;
	right = nb;
	while (left <= right)
	{
		mid = left + (right - left) / 2;
		if (mid <= nb / mid)
			left = mid + 1;
		else
			right = mid - 1;
	}
	return (right);
}
