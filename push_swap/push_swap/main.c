/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: njun-hao <njun-hao@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 17:22:15 by jelau             #+#    #+#             */
/*   Updated: 2026/12/17 16:38:11 by njun-hao         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static t_stack	*free_stack(t_stack *stack)
{
	if (!stack)
		return (NULL);
	ft_lstclear(&stack->a, free);
	ft_lstclear(&stack->b, free);
	free(stack);
	return (NULL);
}

/*
Acceptable:
    ./push_swap --bench --bench 1 3 2  
    ./push_swap --medium --bench 1 3 2
    ./push_swap --bench --medium 1 3 2
    ./push_swap --medium --medium 1 3 2
    ./push_swap --simple "1 3 2"
    ./push_swap --simple "1 3 2" 4

	Not acceptable:
    ./push_swap --benchaaa 1 3 2
    ./push_swap --simple --medium 1 3 2
    ./push_swap --simple --medium 1 three 2
    ./push_swap 1 3 2 --simple
    ./push_swap 1 3 2 --bench
	./push_swap --simple 3 ++2 1
	./push_swap --simple 3 ++ 1
	./push_swap --simple 3 -- 1
	./push_swap --simple 3 + 1
	./push_swap --simple 3 - 1
	./push_swap --simple "3 + 1"
*/
static t_stack	*create_stack(int argc, char **argv)
{
	t_stack	*stack;
	int		i;
	int		valid;

	stack = ft_calloc(1, sizeof(t_stack));
	if (!stack)
		return (NULL);
	i = 1;
	valid = 1;
	while (valid == 1 && i < argc && ft_strncmp(argv[i], "--", 2) == 0)
		valid = parse_flag(stack, argv[i++]);
	while (valid == 1 && i < argc)
		valid = parse_number(stack, argv[i++]);
	if (!valid)
		return (free_stack(stack));
	if (stack->strategy == NONE)
		stack->strategy = ADAPTIVE;
	assign_disorder(stack);
	return (stack);
}

// static void	display_stack(t_stack *stack)
// {
// 	t_list	*a;
// 	t_list	*b;

// 	a = stack->a;
// 	b = stack->b;
// 	ft_fdprintf(1, "\n\n");
// 	while (a || b)
// 	{
// 		if (a)
// 		{
// 			ft_fdprintf(1, "%d ", *(int *)a->content);
// 			a = a->next;
// 		}
// 		else
// 			ft_fdprintf(1, "  ");
// 		if (b)
// 		{
// 			ft_fdprintf(1, "%d", *(int *)b->content);
// 			b = b->next;
// 		}
// 		else
// 			ft_fdprintf(1, " ");
// 		ft_fdprintf(1, "\n");
// 	}
// 	ft_fdprintf(1, "_ _\na b\n");
// }

int	choose_sort(t_stack *stack)
{
	if (stack->strategy == SIMPLE)
		minmax_sort(stack);
	else if (stack->strategy == MEDIUM)
	{
		if (!chunk_sort(stack))
			return (ft_fdprintf(2, "Error\n"), free_stack(stack), 1);
	}
	else if (stack->strategy == COMPLEX)
		radix_sort(stack);
	else if (stack->strategy == NONE || stack->strategy == ADAPTIVE)
	{
		if (!adaptive_sort(stack))
			return (ft_fdprintf(2, "Error\n"), free_stack(stack), 1);
	}
	return (0);
}

int	main(int argc, char *argv[])
{
	t_stack	*stack;

	stack = create_stack(argc, argv);
	if (!stack)
		return (ft_fdprintf(2, "Error\n"), 1);
	if (!stack->a)
		return (free_stack(stack), 0);
	if (!sorted(stack->a))
	{
		if (choose_sort(stack) != 0)
			return (1);
	}
	if (stack->bench)
		display_bench(stack);
	free_stack(stack);
	return (0);
}
