/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_number.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:33:10 by jelau             #+#    #+#             */
/*   Updated: 2026/12/16 18:37:13 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_duplicate(t_list *lst, int value)
{
	while (lst != NULL)
	{
		if (*((int *)lst->content) == value)
			return (1);
		lst = lst->next;
	}
	return (0);
}

/*
Check string's number is (int)
	check num character is within INT_MIN and INT_MAX
	2,147,483,647 (10 char excluding \0)
	-2,147,483,648 (11 char excluding \0)
*/
static int	is_int(char *str)
{
	long long	value;
	int			sign;
	int			i;

	sign = 1;
	i = 0;
	if (str[i] == '-')
		sign = -1;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (!ft_isdigit(str[i]))
		return (0);
	value = 0;
	while (ft_isdigit(str[i]))
	{
		value = value * 10 + (str[i] - '0');
		if (sign * value < INT_MIN || sign * value > INT_MAX)
			return (0);
		i++;
	}
	if (str[i] != '\0')
		return (0);
	return (1);
}

static int	add_number(t_stack *stack, char *str)
{
	int		*value;
	t_list	*node;

	if (!is_int(str))
		return (0);
	value = malloc(sizeof(int));
	if (!value)
		return (0);
	*value = ft_atoi(str);
	if (is_duplicate(stack->a, *value))
	{
		free(value);
		return (0);
	}
	node = ft_lstnew(value);
	if (!node)
	{
		free(value);
		return (0);
	}
	ft_lstadd_back(&stack->a, node);
	stack->size++;
	return (1);
}

int	parse_number(t_stack *stack, char *str)
{
	char	**array;
	int		valid;
	int		i;

	array = ft_split(str, ' ');
	if (!array)
		return (0);
	valid = (array[0] != NULL);
	i = 0;
	while (valid != 0 && array[i] != NULL)
	{
		valid = add_number(stack, array[i]);
		i++;
	}
	while (i >= 0)
	{
		free(array[i]);
		i--;
	}
	free(array);
	return (valid);
}
