/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_rrr.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 17:38:10 by jelau             #+#    #+#             */
/*   Updated: 2026/12/18 16:03:20 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
reverse rotate a
Shift down all elements of stack a by one.
The last element becomes the first one.
*/
void	rra(t_stack *stack, int rrr)
{
	t_list	*temp_last;
	t_list	*temp_secondlast;

	(stack->rra)++;
	if (!rrr)
		ft_fdprintf(1, "rra\n");
	if (stack->a == NULL || stack->a->next == NULL)
		return ;
	temp_secondlast = stack->a;
	while (temp_secondlast->next->next != NULL)
		temp_secondlast = temp_secondlast->next;
	temp_last = temp_secondlast->next;
	ft_lstadd_front(&stack->a, temp_last);
	temp_secondlast->next = NULL;
}

/*
reverse rotate b
Shift down all elements of stack b by one.
The last element becomes the first one.
*/
void	rrb(t_stack *stack, int rrr)
{
	t_list	*temp_last;
	t_list	*temp_secondlast;

	(stack->rrb)++;
	if (!rrr)
		ft_fdprintf(1, "rrb\n");
	if (stack->b == NULL || stack->b->next == NULL)
		return ;
	temp_secondlast = stack->b;
	while (temp_secondlast->next->next != NULL)
		temp_secondlast = temp_secondlast->next;
	temp_last = temp_secondlast->next;
	ft_lstadd_front(&stack->b, temp_last);
	temp_secondlast->next = NULL;
}

/*
reverse rotate a & b
rra and rrb at the same time.
*/
void	rrr(t_stack *stack)
{
	(stack->rrr)++;
	(stack->rra)--;
	(stack->rrb)--;
	rra(stack, 1);
	rrb(stack, 1);
	ft_fdprintf(1, "rrr\n");
}
