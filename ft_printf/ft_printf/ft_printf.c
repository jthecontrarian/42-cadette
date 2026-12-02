/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 11:48:03 by jelau             #+#    #+#             */
/*   Updated: 2026/12/01 14:05:31 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "ft_printf.h"

static size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i] != '\0')
	{
		i++;
	}
	return (i);
}

static void	ft_putstr_fd(char *s, int fd)
{
	size_t	i;

	i = 0;
	while (s[i] != '\0')
	{
		ft_putchar_fd(s[i], fd);
		i++;
	}
}

int	ft_printf(const char *, ...)
{
    int len_str; // count total number of characters including escapes
	int count_percent;

	va_list	args;
	int	i;

	char *printable[1000]; // how to size this buffer...

	//Initialize va_list
	va_start(args, count);
	
	printable = va_arg(args, str);

	len_str = ft_strlen(printable);

	count_percent = 0;
	i = 0;
	while (i < len_str)
	{
		if (printable[i] == '%')
			count_percent++;
		i++;
	}

	i = 0;
	while (i < count_percent)
	{
		ft_putstr_fd(va_arg(args, <type here>));
		i++;
	}

	




	va_end(args);
}

/*
printf("\0") doesnt compile with `cc -Wall, -Wextra, and -Werror` as it gives an error
Hence, it cannot take something like "abc\0abc" as the 0th argument.
*/

#include <stdio.h>

int	main(void)
{
	printf("%s\n", "abcd");
	// printf("a\nbc");
	return (0);
}