/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 14:45:33 by jelau             #+#    #+#             */
/*   Updated: 2026/11/30 22:21:50 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
i + len_little <= len
Suppose we have the elements a to e, then we will only sample three times
	a b c d e
	[   ]
	  [   ]
		[   ]	
Which can happen only if it is less than or equal to len.
*/

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	len_little;

	len_little = ft_strlen(little);
	if (len_little == 0)
		return ((char *)big);
	i = 0;
	while (i + len_little <= len)
	{
		if (big[i] == '\0')
			return (NULL);
		if (ft_strncmp(big + i, little, len_little) == 0)
			return ((char *)(big + i));
		i++;
	}
	return (NULL);
}
