/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: njun-hao <njun-hao@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 22:04:10 by njun-hao          #+#    #+#             */
/*   Updated: 2026/12/16 20:50:21 by njun-hao         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	display_disorder(t_stack *stack)
{
	ft_fdprintf(2, "[bench] disorder:  %u.", (stack->disorder / 100));
	if ((stack->disorder % 100) < 10)
	{
		ft_fdprintf(2, "0");
		if (stack->disorder % 100 == 0)
			ft_fdprintf(2, "0");
		else
			ft_fdprintf(2, "%u", (stack->disorder % 100));
	}
	else
		ft_fdprintf(2, "%u", stack->disorder % 100);
	ft_fdprintf(2, "%%\n");
}

static void	display_strategy(t_stack *stack)
{
	ft_fdprintf(2, "[bench] strategy:  ");
	if (stack->strategy == 0 || stack->strategy == 4)
	{
		ft_fdprintf(2, "Adaptive / ");
		if (stack->disorder < 2000)
			ft_fdprintf(2, "O(n\xC2\xB2)");
		else if (stack->disorder < 5000)
			ft_fdprintf(2, "O(n√n)");
		else
			ft_fdprintf(2, "O(n log n)");
	}
	else if (stack->strategy == 1)
		ft_fdprintf(2, "Simple / O(n\xC2\xB2)");
	else if (stack->strategy == 2)
		ft_fdprintf(2, "Medium / O(n√n)");
	else if (stack->strategy == 3)
		ft_fdprintf(2, "Complex / O(n log n)");
	ft_fdprintf(2, "\n");
}

static void	display_ops(t_stack *stack)
{
	unsigned int	total_ops;

	total_ops = stack->sa + stack->sb + stack->ss
		+ stack->pa + stack->pb
		+ stack->ra + stack->rb + stack->rr
		+ stack->rra + stack->rrb + stack->rrr;
	ft_fdprintf(2, "[bench] total_ops:  %u\n", total_ops);
	ft_fdprintf(2, "[bench] sa:  %u  sb:  %u  ss:  %u  pa:  %u  pb:  %u\n",
		stack->sa, stack->sb, stack->ss, stack->pa, stack->pb);
	ft_fdprintf(2, "[bench] ra:  %u  rb:  %u  rr:  %u  ",
		stack->ra, stack->rb, stack->rr);
	ft_fdprintf(2, "rra:  %u  rrb:  %u  rrr:  %u\n",
		stack->rra, stack->rrb, stack->rrr);
}

void	display_bench(t_stack *stack)
{
	display_disorder(stack);
	display_strategy(stack);
	display_ops(stack);
}
