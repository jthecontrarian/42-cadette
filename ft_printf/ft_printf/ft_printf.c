/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 11:48:03 by jelau             #+#    #+#             */
/*   Updated: 2026/11/29 12:16:35 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include "ft_printf.h"

int	ft_printf(const char *, ...)
{
    int count_char; // count total number of characters including escapes
	int count_sub; // count total number of % substitutes

	while ()


	count_char = 0;
    return (count_char);
    return (-1);
}

/*
printf("\0") doesnt compile with `cc -Wall, -Wextra, and -Werror` as it gives an error
Hence, it cannot take something like "abc\0abc" as the 0th argument.
*/

#include <stdio.h>

int	main(void)
{
	printf("abc");
	return (0);
}