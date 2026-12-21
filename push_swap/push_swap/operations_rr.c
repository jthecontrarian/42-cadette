/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_rr.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 17:38:03 by jelau             #+#    #+#             */
/*   Updated: 2026/12/18 16:03:14 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
rotate a
Shift up all elements of stack a by one.
The first element becomes the last one.
*/
void	ra(t_stack *stack, int rr)
{
	t_list	*temp;

	(stack->ra)++;
	if (!rr)
		ft_fdprintf(1, "ra\n");
	if (stack->a == NULL || stack->a->next == NULL)
		return ;
	temp = stack->a;
	stack->a = stack->a->next;
	temp->next = NULL;
	ft_lstadd_back(&stack->a, temp);
}

/*
rotate b
Shift up all elements of stack b by one.
The first element becomes the last one.
*/
void	rb(t_stack *stack, int rr)
{
	t_list	*temp;

	(stack->rb)++;
	if (!rr)
		ft_fdprintf(1, "rb\n");
	if (stack->b == NULL || stack->b->next == NULL)
		return ;
	temp = stack->b;
	stack->b = stack->b->next;
	temp->next = NULL;
	ft_lstadd_back(&stack->b, temp);
}

/*
rotate a & b
ra and rb at the same time.
*/
void	rr(t_stack *stack)
{
	(stack->rr)++;
	(stack->ra)--;
	(stack->rb)--;
	ra(stack, 1);
	rb(stack, 1);
	ft_fdprintf(1, "rr\n");
}
