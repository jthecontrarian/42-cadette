/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 23:43:02 by jelau             #+#    #+#             */
/*   Updated: 2026/12/16 18:42:32 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <stddef.h>
# include <stdarg.h>
# include <stdlib.h>
# include <limits.h>
# include "libft.h"
# include "ft_printf.h"
# define NONE 0
# define SIMPLE 1
# define MEDIUM 2
# define COMPLEX 3
# define ADAPTIVE 4

typedef struct s_stack
{
	t_list	*a;
	t_list	*b;
	size_t	size;
	int		bench;
	int		strategy;
	size_t	disorder;
	size_t	sa;
	size_t	sb;
	size_t	ss;
	size_t	pa;
	size_t	pb;
	size_t	ra;
	size_t	rb;
	size_t	rr;
	size_t	rra;
	size_t	rrb;
	size_t	rrr;
}			t_stack;

typedef struct s_int_index
{
	size_t	index;
	int		number;
}			t_int_index;

float	compute_disorder(t_stack *s);
void	sa(t_stack *stack);
void	sb(t_stack *stack);
void	ss(t_stack *stack);
void	pa(t_stack *stack);
void	pb(t_stack *stack);
void	ra(t_stack *stack);
void	rb(t_stack *stack);
void	rr(t_stack *stack);
void	rra(t_stack *stack);;
void	rrb(t_stack *stack);
void	rrr(t_stack *stack);
int		ft_lst_max(t_list *lst);
int		ft_lst_istophalf(t_list *lst, int value);
void	minmax_sort(t_stack *stack);
void	chunk_sort(t_stack *stack);
t_stack	*radix_sort(t_stack *stack);
t_stack	*adaptive_sort(t_stack *stack);
void	display_bench(t_stack *stack);
void	assign_disorder(t_stack *stack);
int		sorted(t_list *lst);
int		parse_number(t_stack *stack, char *str);
int		parse_flag(t_stack *stack, char *arg);

#endif