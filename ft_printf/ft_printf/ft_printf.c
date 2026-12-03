/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 11:48:03 by jelau             #+#    #+#             */
/*   Updated: 2026/12/03 17:43:54 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/*
The number of hex digits in a non-negative integer n equals the number of
times n can be divided by 16 (integer division) before the result is less
than 16, plus 1. The extra 1 is the final remaining value, which is itself
one hex digit

.e.g.
	1000(base 10) = 3E8(base 16)
	
	floor(1000 / 16) = 62
	floor(62 / 16) = 3

	e.g.
	
		1000 (base 10) = 3E8 (base 16)

		1000 / 16 = 62	(62 >= 16, keep dividing)
		  62 / 16 = 3	(3 < 16, stop)

		That is 2 divisions, plus 1 for the final digit = 3 hex digits.

		Special case: n = 0 needs no division (0 < 16), so the count is 0 + 1 = 1,
		which correctly gives the single digit "0".

 	In general, for n >= 1:  number of digits = floor(log16(n)) + 1

	As for actual conversion, we will use modulo to compute the each digits starting 
	from right to left

	e.g. (cont.)
	
		Working from right to left

		1000 (base 10) = 3E8 (base 16)

		1000 % 16 = 8	->	digits[8] = '8'

		1000 / 16 = 62
		  62 % 16 = 14	-> digits[14] = 'E'
		
		  62 / 16 = 3
		   3 % 16 = 3	-> digits[14] = '3'
*/
static char *ft_itoa_hex(size_t n)
{
    size_t    		tmp;
    int             len;
    char            *str;
    const char      *digits;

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

static int	ft_strlen(const char *s)
{
	int	i;

	i = 0;
	while (s[i] != '\0')
	{
		i++;
	}
	return (i);
}

static int	ft_putchar(char c)
{
	write(1, &c, 1);
	return (1);
}

static int	ft_putstr(char *s)
{
	int	len;

	len = ft_strlen(s);
	write(1, s, len);
	return (len);
}

static int	ft_putnbr(int n)
{
	int	len;

	len = 0;
	if (n == -2147483648)
	{
		ft_putstr("-2147483648");
		return (11);
	}
	if (n < 0)
	{
		ft_putchar('-');
		len++;
		n = -n;
	}
	if (n >= 10)
		len += ft_putnbr(n / 10);
	ft_putchar(n % 10 + '0');
	len++;
	return (len);
}

static int	ft_putnbr_unsigned(unsigned int n)
{
	int	count;

	count = 0;
	if (n >= 10)
		count += ft_putnbr_unsigned(n / 10);
	count += ft_putchar((n % 10) + '0');
	return (count);
}

static void	ft_strtoupper(char *s)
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

int	ft_printf(const char *s, ...)
{
	int		count;
	int		i;
	char	*hex_str;
	size_t	addr;
	va_list	args;

	va_start(args, s);
	count = 0;
	i = 0;
	while (s[i] != '\0')
	{
		if (s[i] == '%' && s[i + 1] == '\0')
			break ;
		if (s[i] == '%')
		{
			i++;
			if (s[i] == 'c')
				count += ft_putchar(va_arg(args, int));
			else if (s[i] == 's')
				count += ft_putstr(va_arg(args, char *));
			else if (s[i] == 'p')
			{
				addr = (size_t)va_arg(args, void *);

				if (addr == 0)
					count += ft_putstr("(nil)");
				else
				{
					count += ft_putstr("0x");
					hex_str = ft_itoa_hex(addr);
					count += ft_putstr(hex_str);
					free(hex_str);
				}
			}
			else if (s[i] == 'd')
				count += ft_putnbr(va_arg(args, int));
			else if (s[i] == 'i')
				count += ft_putnbr(va_arg(args, int));
			else if (s[i] == 'u')
				count += ft_putnbr_unsigned(va_arg(args, unsigned int));
			else if (s[i] == 'x')
			{	
				hex_str = ft_itoa_hex(va_arg(args, unsigned int));
				count += ft_putstr(hex_str);
				free(hex_str);
			}
			else if (s[i] == 'X')
			{	
				hex_str = ft_itoa_hex(va_arg(args, unsigned int));
				ft_strtoupper(hex_str);
				count += ft_putstr(hex_str);
				free(hex_str);
			}
			else if (s[i] == '%')
				count += ft_putchar('%');
			else
			{
				va_end(args);
				return (-1);
			}
			i++;
		}
		else
		{
			count += ft_putchar(s[i]);
			i++;
		}
	}
	va_end(args);
	return (count);
}

#include <stdio.h>
#include <limits.h>

int	main(void)
{
	// // No specifier tests
	// printf("abc\n");
	// printf(" // returned_value = %d\n", ft_printf("abc")); // returns 3

	// // Specifier %p tests
	// int x = 42;
	// int y = 67;
	// int z = 69;
	// printf("%p\n", &x);
	// printf(" // returned_value = %d\n", ft_printf("%p", &x));
	// printf("%p\n", &y);
	// printf(" // returned_value = %d\n", ft_printf("%p", &y));
	// printf("%p\n", &z);
	// printf(" // returned_value = %d\n", ft_printf("%p", &z));
	// printf("%p\n", NULL);
	// printf(" // returned_value = %d\n", ft_printf("%p", NULL));
	// printf("%p\n", (void *)0);
	// printf(" // returned_value = %d\n", ft_printf("%p", (void *)0));
	// printf("%p\n", (void *)1);
	// printf(" // returned_value = %d\n", ft_printf("%p", (void *)1));
	// printf("%p\n", (void *)9);
	// printf(" // returned_value = %d\n", ft_printf("%p", (void *)9));
	// printf("%p\n", (void *)10);
	// printf(" // returned_value = %d\n", ft_printf("%p", (void *)10));
	// printf("%p\n", (void *)15);
	// printf(" // returned_value = %d\n", ft_printf("%p", (void *)15));
	// printf("%p\n", (void *)16);
	// printf(" // returned_value = %d\n", ft_printf("%p", (void *)16));
	// printf("%p\n", (void *)1000);
	// printf(" // returned_value = %d\n", ft_printf("%p", (void *)1000));
	// printf("abc%p\n", (void *)-1);
	// printf(" // returned_value = %d\n", ft_printf("abc%p", (void *)-1));

	// // Specifier %x tests
    // printf("%x\n", 0); // 0
	// printf(" // returned_value = %d\n", ft_printf("%x", 0));
    // printf("%x\n", 1); // 1
	// printf(" // returned_value = %d\n", ft_printf("%x", 1));
    // printf("%x\n", 10); // a
	// printf(" // returned_value = %d\n", ft_printf("%x", 10));
    // printf("%x\n", 15); // f
	// printf(" // returned_value = %d\n", ft_printf("%x", 15));
    // printf("%x\n", 16); // 10
	// printf(" // returned_value = %d\n", ft_printf("%x", 16));
	// printf("%x\n", 1000); // 3e8
	// printf(" // returned_value = %d\n", ft_printf("%x", 1000));
	// printf("%x\n", INT_MAX); //7fffffff
	// printf(" // returned_value = %d\n", ft_printf("%x", INT_MAX));
	// printf("%x\n", INT_MIN); //80000000
	// printf(" // returned_value = %d\n", ft_printf("%x", INT_MIN));
	// printf("%x\n", -1); // ffffffff
	// printf(" // returned_value = %d\n", ft_printf("%x", -1));
	// printf("%x\n", -10); // fffffff6
	// printf(" // returned_value = %d\n", ft_printf("%x", -10));

	// // Specifier %X tests
    // printf("%X\n", 0); // 0
	// printf(" // returned_value = %d\n", ft_printf("%X", 0));
    // printf("%X\n", 1); // 1
	// printf(" // returned_value = %d\n", ft_printf("%X", 1));
    // printf("%X\n", 10); // a
	// printf(" // returned_value = %d\n", ft_printf("%X", 10));
    // printf("%X\n", 15); // f
	// printf(" // returned_value = %d\n", ft_printf("%X", 15));
    // printf("%X\n", 16); // 10
	// printf(" // returned_value = %d\n", ft_printf("%X", 16));
	// printf("%X\n", 1000); // 3E8
	// printf(" // returned_value = %d\n", ft_printf("%X", 1000));
	// printf("%X\n", INT_MAX); //7FFFFFFF
	// printf(" // returned_value = %d\n", ft_printf("%X", INT_MAX));
	// printf("%X\n", INT_MIN); //80000000
	// printf(" // returned_value = %d\n", ft_printf("%X", INT_MIN));
	// printf("%X\n", -1); // FFFFFFFF
	// printf(" // returned_value = %d\n", ft_printf("%X", -1));
	// printf("%X\n", -10); // FFFFFFF6
	// printf(" // returned_value = %d\n", ft_printf("%X", -10));

	// // Specifier %u tests
	// printf("%u\n", 0);
	// printf(" // returned_value = %d\n", ft_printf("%u", 0));
	// printf("%u\n", 1);
	// printf(" // returned_value = %d\n", ft_printf("%u", 1));
	// printf("%u\n", 123);
	// printf(" // returned_value = %d\n", ft_printf("%u", 123));
	// printf("%u\n", INT_MAX);
	// printf(" // returned_value = %d\n", ft_printf("%u", INT_MAX));
	// printf("%u\n", -1);
	// printf(" // returned_value = %d\n", ft_printf("%u", -1));
	// printf("%u\n", -123);
	// printf(" // returned_value = %d\n", ft_printf("%u", -123));
	// printf("%u\n", INT_MIN);
	// printf(" // returned_value = %d\n", ft_printf("%u", INT_MIN));

	// // Specifier %% tests
	// printf("%%\n");
	// printf(" // returned_value = %d\n", ft_printf("%%"));
	// printf("%%%%\n");
	// printf(" // returned_value = %d\n", ft_printf("%%%%"));
	// printf("abc%%\n");
	// printf(" // returned_value = %d\n", ft_printf("abc%%"));

	// // Specifier %c tests
	// printf(" // returned_value = %d\n", ft_printf("abc%c", 'd')); // returns 7 as the % and d is read as separate character

	// // Specifier %s tests
	// printf(" // returned_value = %d\n", printf("abc%s", "abc"));

	// // Specifier %d tests
	// printf(" // returned_value = %d\n", ft_printf("abc%d", 7));
	// printf(" // returned_value = %d\n", ft_printf("abc%d", 0));
	// printf(" // returned_value = %d\n", ft_printf("abc%d", -7));

	// // Specifier %i tests
	// printf(" // returned_value = %d\n", printf("abc%i", -123)); 

	// Fail case
	// printf(" // returned_value = %d\n", ft_printf(""));
	// printf(" // returned_value = %d\n", printf(""));
	// printf(" // returned_value = %d\n", ft_printf("", 1));
	// printf(" // returned_value = %d\n", printf("", 1));

	// printf(" // returned_value = %d\n", ft_printf("abc%"));
	// printf(" // returned_value = %d\n", printf("abc%"));
	// printf(" // returned_value = %d\n", ft_printf("abc%", 1));
	// printf(" // returned_value = %d\n", printf("abc%", 1));

	// printf(" // returned_value = %d\n", ft_printf("abc%%%"));
	// printf(" // returned_value = %d\n", printf("abc%%%"));
	// printf(" // returned_value = %d\n", ft_printf("abc%%%", 1));
	// printf(" // returned_value = %d\n", printf("abc%%%", 1));

	// printf(" // returned_value = %d\n", ft_printf("abc% %"));
	// printf(" // returned_value = %d\n", printf("abc% %"));
	// printf(" // returned_value = %d\n", ft_printf("abc% %", 1));
	// printf(" // returned_value = %d\n", printf("abc% %", 1));

	// printf(" // returned_value = %d\n", ft_printf("abc% % "));
	// printf(" // returned_value = %d\n", printf("abc% % "));
	// printf(" // returned_value = %d\n", ft_printf("abc% % ", 1));
	// printf(" // returned_value = %d\n", printf("abc% % ", 1));

	// printf(" // returned_value = %d\n", ft_printf("abc%l%l"));
	// printf(" // returned_value = %d\n", printf("abc%l%l"));
	// printf(" // returned_value = %d\n", ft_printf("abc%l%l", 1));
	// printf(" // returned_value = %d\n", printf("abc%l%l", 1));

	// printf(" // returned_value = %d\n", ft_printf("abc% %l"));
	// printf(" // returned_value = %d\n", printf("abc% %l"));
	// printf(" // returned_value = %d\n", ft_printf("abc% %l", 1));
	// printf(" // returned_value = %d\n", printf("abc% %l", 1));	
	
	// printf(" // returned_value = %d\n", ft_printf("abc%f"));
	// printf(" // returned_value = %d\n", printf("abc%f"));
	// printf(" // returned_value = %d\n", ft_printf("abc%f", 1.1));
	// printf(" // returned_value = %d\n", printf("abc%f", 1.1));

	return (0);
}

