/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 15:31:29 by jelau             #+#    #+#             */
/*   Updated: 2026/11/30 16:00:57 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	count_substring(char const *str, char c)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (str[i] != '\0')
	{
		if (str[i] != c)
		{
			count++;
			while (str[i] != '\0' && str[i] != c)
				i++;
		}
		else
			i++;
	}
	return (count);
}

static char	**free_all(char **array, int index)
{
	int	i;

	i = 0;
	while (i < index)
	{
		free(array[i]);
		i++;
	}
	free(array);
	return (NULL);
}

char	**ft_split(char const *str, char c)
{
	char	**array;
	int		i;
	int		old_i;
	int		index;

	array = ft_calloc((count_substring(str, c) + 1), sizeof(char *));
	if (!array)
		return (NULL);
	i = 0;
	index = 0;
	while (str[i] != '\0')
	{
		while (str[i] != '\0' && str[i] == c)
			i++;
		if (str[i] == '\0')
			break ;
		old_i = i;
		while (str[i] != '\0' && str[i] != c)
			i++;
		array[index] = ft_substr(str, old_i, i - old_i);
		if (!array[index])
			return (free_all(array, index));
		index++;
	}
	return (array);
}
