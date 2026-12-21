/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_chunk.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 17:31:30 by jelau             #+#    #+#             */
/*   Updated: 2026/12/18 14:38:27 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	assign_index(t_stack *stack)
{
	t_list		*ptr;
	t_list		*ptr2;

	ptr = stack->a;
	while (ptr != NULL)
	{
		ptr2 = stack->a;
		while (ptr2 != NULL)
		{
			if (((t_int_index *)(ptr->content))->number <
				((t_int_index *)(ptr2->content))->number)
			{
				(((t_int_index *)(ptr2->content))->index)++;
			}
			ptr2 = ptr2->next;
		}
		ptr = ptr->next;
	}
}

/*
	step 1: zero initialize the index column
	step 2: set the index

	number	3	4	2	1
	index	0	0	0	0
			^
			ptr

			^
			ptr2
*/

t_stack	*index_stack_a(t_stack *stack)
{
	t_int_index	*new_content;
	t_list		*new;
	t_list		*ptr;
	t_list		*new_node;

	new = NULL;
	ptr = stack->a;
	while (ptr != NULL)
	{
		new_content = ft_calloc(1, sizeof(t_int_index));
		if (!new_content)
			return (ft_lstclear(&new, free), (t_stack *)0);
		new_content->number = *(int *)(ptr->content);
		new_node = ft_lstnew(new_content);
		if (!new_node)
			return (ft_lstclear(&new, free), free(new_content), (t_stack *)0);
		ft_lstadd_back(&new, new_node);
		ptr = ptr->next;
	}
	ft_lstclear(&stack->a, free);
	stack->a = new;
	assign_index(stack);
	return (stack);
}

/*
	step 1: prepare floor(sqrt(stack->size)) chunks (last chunk may have more
		elements than other chunks)
	step 2: index stack a from smallest to biggest starting from 0
	
	step 3: use ra to rotate stack a and pb to push the n-th chunk elements
		(biggest numbers first) to stack b
	step 4: repeat step 3 for consecutive chunk till stack a is empty

	step 5: use rb to rotate stack b and pa to push the 0th chunk elements to
		stack a (push biggest elements first)
	step 6: repeat step 5 for consecutive chunk till stack b is empty
*/
void	push_to_b(t_stack *stack, size_t chunk_size)
{
	size_t	pushed;
	size_t	high;

	pushed = 0;
	high = chunk_size;
	while (stack->a != NULL)
	{
		if (((t_int_index *)(stack->a->content))->index < high)
		{
			pb(stack);
			pushed++;
			if (pushed == high)
			{
				high = high + chunk_size;
				if (high + chunk_size > stack->size)
					high = stack->size;
			}
		}
		else
			ra(stack, 0);
	}
}

t_stack	*chunk_sort(t_stack *stack)
{
	size_t	chunk_size;
	int		max;

	if (stack->size <= 5)
		return (mini_sort(stack), stack);
	if (!index_stack_a(stack))
		return (0);
	chunk_size = ft_sqrt(stack->size);
	push_to_b(stack, chunk_size);
	while (stack->b != NULL)
	{
		max = ft_lst_max(stack->b);
		while (*((int *)stack->b->content) != max)
		{
			if (ft_lst_istophalf(stack->b, max))
				rb(stack, 0);
			else
				rrb(stack, 0);
		}
		pa(stack);
	}
	return (stack);
}

/*
// For debugging
static void	print_s_int_index(t_list *lst)
{
	ft_fdprintf(1, "===\nindex number\n");
    while (lst != NULL)
    {
		ft_fdprintf(1, "%u     %d\n", ((t_int_index *)(lst->content))->index,
		((t_int_index *)(lst->content))->number);
        lst = lst->next;
    }
	ft_fdprintf(1, "===\n");
}
*/