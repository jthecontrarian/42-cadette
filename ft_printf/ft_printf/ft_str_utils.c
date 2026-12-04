/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 19:03:38 by jelau             #+#    #+#             */
/*   Updated: 2026/12/04 13:40:32 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/*
The number of hexadecimal digits in a integer n equals the number of times n 
can be  divided by 16 (integer division) before the result is less than 16, 
plus 1. The extra 1 is the final remaining value, which is itself one hex digit.

Once the number of digits is determined, we will use modulo to compute each
digits starting from right to left.

.e.g.
	Take for example the conversion 1000(base 10) = 3E8(base 16)
	


		floor(1000 / 16) = 62	(62 >= 16, keep dividing)
		  floor(62 / 16) = 3	(3 < 16, stop)

		That is 2 divisions, plus 1 for the final digit = 3 hex digits.

		Special case: n = 0 needs no division (0 < 16), so the count is 
		0 + 1 = 1, which correctly gives the single digit "0".

 	Hence, we can conclude in general, for n >= 1 :
		
		digits = floor(log16(n)) + 1

As for actual conversion, we will use modulo to compute the each digits 
starting from right to left

e.g. (cont.)

	Working from right to left

	1000 (base 10) = 3E8 (base 16)

	1000 % 16 = 8	->	digits[8] = '8'

	1000 / 16 = 62
		62 % 16 = 14	-> digits[14] = 'E'
	
		62 / 16 = 3
		3 % 16 = 3	-> digits[3] = '3'
*/
char	*ft_itoa_hex(size_t n)
{
	size_t		tmp;
	int			len;
	char		*str;
	const char	*digits;

	digits = "0123456789abcdef";
	tmp = n;
	len = 1;
	while (tmp >= 16)
	{
		tmp = tmp / 16;
		len++;
	}
	str = malloc(len + 1);
	if (!str)
		return (NULL);
	str[len] = '\0';
	while (len--)
	{
		str[len] = digits[n % 16];
		n /= 16;
	}
	return (str);
}

int	ft_strlen(const char *s)
{
	int	i;

	i = 0;
	while (s[i] != '\0')
	{
		i++;
	}
	return (i);
}

void	ft_strtoupper(char *s)
{
	int	i;

	i = 0;
	while (s[i] != '\0')
	{
		if (s[i] >= 'a' && s[i] <= 'z')
		{
			s[i] = s[i] - 32;
		}
		i++;
	}
}
