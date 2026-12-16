/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_rr.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 17:38:03 by jelau             #+#    #+#             */
/*   Updated: 2026/12/16 18:27:28 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
rotate a
Shift up all elements of stack a by one.
The first element becomes the last one.
*/
void	ra(t_stack *stack)
{
	t_list	*temp;

	(stack->ra)++;
	if (stack->a == NULL || stack->a->next == NULL)
		return ;
	temp = stack->a;
	stack->a = stack->a->next;
	temp->next = NULL;
	ft_lstadd_back(&stack->a, temp);
	ft_fdprintf(1, "ra\n");
}

/*
rotate b
Shift up all elements of stack b by one.
The first element becomes the last one.
*/
void	rb(t_stack *stack)
{
	t_list	*temp;

	(stack->rb)++;
	if (stack->b == NULL || stack->b->next == NULL)
		return ;
	temp = stack->b;
	stack->b = stack->b->next;
	temp->next = NULL;
	ft_lstadd_back(&stack->b, temp);
	ft_fdprintf(1, "rb\n");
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
	ra(stack);
	rb(stack);
}
