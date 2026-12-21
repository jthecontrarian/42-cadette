/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_sp.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 17:37:46 by jelau             #+#    #+#             */
/*   Updated: 2026/12/18 16:03:29 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
swap a
Swap the first two elements at the top of stack a. Do nothing if there is only
one or no elements.
*/
void	sa(t_stack *stack, int ss)
{
	t_list	*l;
	t_list	*r;
	void	*temp;

	(stack->sa)++;
	if (!ss)
		ft_fdprintf(1, "sa\n");
	if (stack->a == NULL || stack->a->next == NULL)
		return ;
	l = stack->a;
	r = l->next;
	temp = l->content;
	l->content = r->content;
	r->content = temp;
}

/*
swap b
Swap the first two elements at the top of stack b. 
Do nothing if there is only one or no elements.
*/
void	sb(t_stack *stack, int ss)
{
	t_list	*l;
	t_list	*r;
	void	*temp;

	(stack->sb)++;
	if (!ss)
		ft_fdprintf(1, "sb\n");
	if (stack->b == NULL || stack->b->next == NULL)
		return ;
	l = stack->b;
	r = l->next;
	temp = l->content;
	l->content = r->content;
	r->content = temp;
}

/*
swap a & b
sa and sb at the same time
*/
void	ss(t_stack *stack)
{
	(stack->ss)++;
	(stack->sa)--;
	(stack->sb)--;
	sa(stack, 1);
	sb(stack, 1);
	ft_fdprintf(1, "ss\n");
}

/*
push a
Take the first element at the top of b and put it at the top of a.
Do nothing if b is empty.
*/
void	pa(t_stack *stack)
{
	t_list	*temp;

	(stack->pa)++;
	if (stack->b == NULL)
		return ;
	temp = stack->b->next;
	ft_lstadd_front(&stack->a, stack->b);
	stack->b = temp;
	ft_fdprintf(1, "pa\n");
}

/*
push b
Take the first element at the top of a and put it at the top of b.
Do nothing if a is empty.
*/
void	pb(t_stack *stack)
{
	t_list	*temp;

	(stack->pb)++;
	if (stack->a == NULL)
		return ;
	temp = stack->a->next;
	ft_lstadd_front(&stack->b, stack->a);
	stack->a = temp;
	ft_fdprintf(1, "pb\n");
}
