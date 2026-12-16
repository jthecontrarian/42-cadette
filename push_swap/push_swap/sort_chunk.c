/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_chunk.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 17:31:30 by jelau             #+#    #+#             */
/*   Updated: 2026/12/16 18:51:41 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
	// zero initialize the index column
	// set the index
*/
static void	index_stack_a(t_stack *stack)
{
	t_list		*new;
	t_int_index	*new_content;
	t_list		*ptr;
	t_list		*ptr2;

	new = NULL;
	ptr = stack->a;
	while (ptr != NULL)
	{
		new_content = ft_calloc(1, sizeof(t_int_index));
		new_content->number = *(int *)(ptr->content);
		ft_lstadd_back(&new, ft_lstnew(new_content));
		ptr = ptr->next;
	}
	ft_lstclear(&stack->a, free);
	stack->a = new;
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
Returns the floored square root of nb. Returns 0 only when nb is 0.
*/
static size_t	ft_sqrt(size_t nb)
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
void	chunk_sort(t_stack *stack)
{
	size_t	chunk_size;
	size_t	high;
	size_t	pushed;
	int		max;

	index_stack_a(stack);
	chunk_size = ft_sqrt(stack->size);
	high = chunk_size;
	pushed = 0;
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
			ra(stack);
	}
	while (stack->b != NULL)
	{
		max = ft_lst_max(stack->b);
		while (*((int *)stack->b->content) != max)
		{
			if (ft_lst_istophalf(stack->b, max))
				rb(stack);
			else
				rrb(stack);
		}
		pa(stack);
	}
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