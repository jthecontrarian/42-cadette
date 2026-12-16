/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_flag.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:33:07 by jelau             #+#    #+#             */
/*   Updated: 2026/12/16 18:37:26 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	set_strategy(t_stack *stack, int strategy)
{
	if (stack->strategy != NONE && stack->strategy != strategy)
		return (0);
	stack->strategy = strategy;
	return (1);
}

int	parse_flag(t_stack *stack, char *arg)
{
	if (ft_strncmp(arg, "--bench", 8) == 0)
	{
		stack->bench = 1;
		return (1);
	}
	else if (ft_strncmp(arg, "--simple", 9) == 0)
		return (set_strategy(stack, SIMPLE));
	else if (ft_strncmp(arg, "--medium", 9) == 0)
		return (set_strategy(stack, MEDIUM));
	else if (ft_strncmp(arg, "--complex", 10) == 0)
		return (set_strategy(stack, COMPLEX));
	else if (ft_strncmp(arg, "--adaptive", 11) == 0)
		return (set_strategy(stack, ADAPTIVE));
	else
		return (0);
}
