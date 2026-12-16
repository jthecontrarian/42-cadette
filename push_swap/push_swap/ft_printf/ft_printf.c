/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 11:48:03 by jelau             #+#    #+#             */
/*   Updated: 2026/12/12 22:02:15 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_print_ptr(int fd, void *ptr)
{
	size_t	addr;
	char	*hex_str;
	int		count;

	count = 0;
	addr = (size_t)ptr;
	if (addr == 0)
		return (ft_putstr(fd, "(nil)"));
	count += ft_putstr(fd, "0x");
	hex_str = ft_itoa_hex(addr);
	if (!hex_str)
		return (-1);
	count += ft_putstr(fd, hex_str);
	free(hex_str);
	return (count);
}

static int	ft_print_hex(int fd, unsigned int n, int uppercase)
{
	char	*hex_str;
	int		count;

	hex_str = ft_itoa_hex(n);
	if (!hex_str)
		return (-1);
	if (uppercase)
		ft_strtoupper(hex_str);
	count = ft_putstr(fd, hex_str);
	free(hex_str);
	return (count);
}

static int	print_specifier(int fd, char c, va_list *args)
{
	if (c == 'c')
		return (ft_putchar(fd, va_arg(*args, int)));
	else if (c == 's')
		return (ft_putstr(fd, va_arg(*args, char *)));
	else if (c == 'p')
		return (ft_print_ptr(fd, va_arg(*args, void *)));
	else if (c == 'd' || c == 'i')
		return (ft_putnbr(fd, va_arg(*args, int)));
	else if (c == 'u')
		return (ft_putnbr_unsigned(fd, va_arg(*args, unsigned int)));
	else if (c == 'x')
		return (ft_print_hex(fd, va_arg(*args, unsigned int), 0));
	else if (c == 'X')
		return (ft_print_hex(fd, va_arg(*args, unsigned int), 1));
	else if (c == '%')
		return (ft_putchar(fd, '%'));
	else
		return (-1);
}

int	ft_printf(const char *s, ...)
{
	va_list	args;
	int		i;
	int		count;
	int		returned;

	va_start(args, s);
	count = 0;
	returned = 0;
	i = 0;
	while (s[i] != '\0' && count >= 0)
	{
		if (s[i] == '%' && s[i + 1] != '\0')
			returned = print_specifier(1, s[++i], &args);
		else if (s[i] == '%')
			break ;
		else
			returned = ft_putchar(1, s[i]);
		if (returned < 0)
			count = -1;
		else
			count += returned;
		i++;
	}
	va_end(args);
	return (count);
}

int	ft_fdprintf(int fd, const char *s, ...)
{
	va_list	args;
	int		i;
	int		count;
	int		returned;

	va_start(args, s);
	count = 0;
	returned = 0;
	i = 0;
	while (s[i] != '\0' && count >= 0)
	{
		if (s[i] == '%' && s[i + 1] != '\0')
			returned = print_specifier(fd, s[++i], &args);
		else if (s[i] == '%')
			break ;
		else
			returned = ft_putchar(fd, s[i]);
		if (returned < 0)
			count = -1;
		else
			count += returned;
		i++;
	}
	va_end(args);
	return (count);
}

/*
#include <stdio.h>
#include <limits.h>

int	main(void)
{
	// No specifier tests
	printf(" // returned_value = %d\n", printf("abc"));
	printf(" // returned_value = %d\n", ft_printf("abc"));
	printf(" // returned_value = %d\n", printf("abc\n"));
	printf(" // returned_value = %d\n", ft_printf("abc\n"));

	// Specifier %c tests
	printf(" // returned_value = %d\n", printf("abc%c", 'd'));
	printf(" // returned_value = %d\n", ft_printf("abc%c", 'd'));
	printf(" // returned_value = %d\n", printf("%cbc%c", 'a', 'd'));
	printf(" // returned_value = %d\n", ft_printf("%cbc%c", 'a', 'd'));

	// Specifier %s tests
	printf(" // returned_value = %d\n", printf("abc%s", "abc"));
	printf(" // returned_value = %d\n", ft_printf("abc%s", "abc"));
	printf(" // returned_value = %d\n", printf("abc%s%c", "abc", "abc"));
	printf(" // returned_value = %d\n", ft_printf("abc%s%c", "abc", "abc"));

	// Specifier %p tests
	int x = 42;
	int y = 67;
	int z = 69;
	printf("%p\n", &x);
	printf(" // returned_value = %d\n", ft_printf("%p", &x));
	printf("%p\n", &y);
	printf(" // returned_value = %d\n", ft_printf("%p", &y));
	printf("%p\n", &z);
	printf(" // returned_value = %d\n", ft_printf("%p", &z));
	printf("%p\n", NULL);
	printf(" // returned_value = %d\n", ft_printf("%p", NULL));
	printf("%p\n", (void *)0);
	printf(" // returned_value = %d\n", ft_printf("%p", (void *)0));
	printf("%p\n", (void *)1);
	printf(" // returned_value = %d\n", ft_printf("%p", (void *)1));
	printf("%p\n", (void *)9);
	printf(" // returned_value = %d\n", ft_printf("%p", (void *)9));
	printf("%p\n", (void *)10);
	printf(" // returned_value = %d\n", ft_printf("%p", (void *)10));
	printf("%p\n", (void *)15);
	printf(" // returned_value = %d\n", ft_printf("%p", (void *)15));
	printf("%p\n", (void *)16);
	printf(" // returned_value = %d\n", ft_printf("%p", (void *)16));
	printf("%p\n", (void *)1000);
	printf(" // returned_value = %d\n", ft_printf("%p", (void *)1000));
	printf("abc%p\n", (void *)-1);
	printf(" // returned_value = %d\n", ft_printf("abc%p", (void *)-1));

	// Specifier %d tests
	printf(" // returned_value = %d\n", ft_printf("abc%d", INT_MAX));
	printf(" // returned_value = %d\n", ft_printf("abc%d", 7));
	printf(" // returned_value = %d\n", ft_printf("abc%d", 0));
	printf(" // returned_value = %d\n", ft_printf("abc%d", -7));
	printf(" // returned_value = %d\n", ft_printf("abc%d", INT_MIN));

	// Specifier %i tests
	printf(" // returned_value = %d\n", ft_printf("abc%i", INT_MAX));
	printf(" // returned_value = %d\n", ft_printf("abc%i", 7));
	printf(" // returned_value = %d\n", ft_printf("abc%i", 0));
	printf(" // returned_value = %d\n", ft_printf("abc%i", -7));
	printf(" // returned_value = %d\n", ft_printf("abc%i", INT_MIN));

	// // Specifier %u tests
	printf("%u\n", 0);
	printf(" // returned_value = %d\n", ft_printf("%u", 0));
	printf("%u\n", 1);
	printf(" // returned_value = %d\n", ft_printf("%u", 1));
	printf("%u\n", 123);
	printf(" // returned_value = %d\n", ft_printf("%u", 123));
	printf("%u\n", INT_MAX);
	printf(" // returned_value = %d\n", ft_printf("%u", INT_MAX));
	printf("%u\n", -1);
	printf(" // returned_value = %d\n", ft_printf("%u", -1));
	printf("%u\n", -123);
	printf(" // returned_value = %d\n", ft_printf("%u", -123));
	printf("%u\n", INT_MIN);
	printf(" // returned_value = %d\n", ft_printf("%u", INT_MIN));

	// Specifier %x tests
    printf("%x\n", 0); // 0
	printf(" // returned_value = %d\n", ft_printf("%x", 0));
    printf("%x\n", 1); // 1
	printf(" // returned_value = %d\n", ft_printf("%x", 1));
    printf("%x\n", 10); // a
	printf(" // returned_value = %d\n", ft_printf("%x", 10));
    printf("%x\n", 15); // f
	printf(" // returned_value = %d\n", ft_printf("%x", 15));
    printf("%x\n", 16); // 10
	printf(" // returned_value = %d\n", ft_printf("%x", 16));
	printf("%x\n", 1000); // 3e8
	printf(" // returned_value = %d\n", ft_printf("%x", 1000));
	printf("%x\n", INT_MAX); //7fffffff
	printf(" // returned_value = %d\n", ft_printf("%x", INT_MAX));
	printf("%x\n", INT_MIN); //80000000
	printf(" // returned_value = %d\n", ft_printf("%x", INT_MIN));
	printf("%x\n", -1); // ffffffff
	printf(" // returned_value = %d\n", ft_printf("%x", -1));
	printf("%x\n", -10); // fffffff6
	printf(" // returned_value = %d\n", ft_printf("%x", -10));

	// Specifier %X tests
    printf("%X\n", 0); // 0
	printf(" // returned_value = %d\n", ft_printf("%X", 0));
    printf("%X\n", 1); // 1
	printf(" // returned_value = %d\n", ft_printf("%X", 1));
    printf("%X\n", 10); // a
	printf(" // returned_value = %d\n", ft_printf("%X", 10));
    printf("%X\n", 15); // f
	printf(" // returned_value = %d\n", ft_printf("%X", 15));
    printf("%X\n", 16); // 10
	printf(" // returned_value = %d\n", ft_printf("%X", 16));
	printf("%X\n", 1000); // 3E8
	printf(" // returned_value = %d\n", ft_printf("%X", 1000));
	printf("%X\n", INT_MAX); //7FFFFFFF
	printf(" // returned_value = %d\n", ft_printf("%X", INT_MAX));
	printf("%X\n", INT_MIN); //80000000
	printf(" // returned_value = %d\n", ft_printf("%X", INT_MIN));
	printf("%X\n", -1); // FFFFFFFF
	printf(" // returned_value = %d\n", ft_printf("%X", -1));
	printf("%X\n", -10); // FFFFFFF6
	printf(" // returned_value = %d\n", ft_printf("%X", -10));

	// Specifier %% tests
	printf("%%\n");
	printf(" // returned_value = %d\n", ft_printf("%%"));
	printf("%%%%\n");
	printf(" // returned_value = %d\n", ft_printf("%%%%"));
	printf("abc%%\n");
	printf(" // returned_value = %d\n", ft_printf("abc%%"));

	// Fail case
	printf(" // returned_value = %d\n", printf(""));
	printf(" // returned_value = %d\n", ft_printf(""));
	printf(" // returned_value = %d\n", printf("", 1));
	printf(" // returned_value = %d\n", ft_printf("", 1));
	
	printf(" // returned_value = %d\n", printf("abc%"));
	printf(" // returned_value = %d\n", ft_printf("abc%"));
	printf(" // returned_value = %d\n", printf("abc%", 1));
	printf(" // returned_value = %d\n", ft_printf("abc%", 1));
	
	printf(" // returned_value = %d\n", printf("abc%%%"));
	printf(" // returned_value = %d\n", ft_printf("abc%%%"));
	printf(" // returned_value = %d\n", printf("abc%%%", 1));
	printf(" // returned_value = %d\n", ft_printf("abc%%%", 1));
	
	printf(" // returned_value = %d\n", printf("abc% %"));
	printf(" // returned_value = %d\n", ft_printf("abc% %"));
	printf(" // returned_value = %d\n", printf("abc% %", 1));
	printf(" // returned_value = %d\n", ft_printf("abc% %", 1));
	
	printf(" // returned_value = %d\n", printf("abc% % "));
	printf(" // returned_value = %d\n", ft_printf("abc% % "));
	printf(" // returned_value = %d\n", printf("abc% % ", 1));
	printf(" // returned_value = %d\n", ft_printf("abc% % ", 1));
	
	printf(" // returned_value = %d\n", printf("abc%l%l"));
	printf(" // returned_value = %d\n", ft_printf("abc%l%l"));
	printf(" // returned_value = %d\n", printf("abc%l%l", 1));
	printf(" // returned_value = %d\n", ft_printf("abc%l%l", 1));
	
	printf(" // returned_value = %d\n", printf("abc% %l"));
	printf(" // returned_value = %d\n", ft_printf("abc% %l"));
	printf(" // returned_value = %d\n", printf("abc% %l", 1));	
	printf(" // returned_value = %d\n", ft_printf("abc% %l", 1));
	
	printf(" // returned_value = %d\n", printf("abc%f"));
	printf(" // returned_value = %d\n", ft_printf("abc%f"));
	printf(" // returned_value = %d\n", printf("abc%f", 1.1));
	printf(" // returned_value = %d\n", ft_printf("abc%f", 1.1));
	
	printf(" // returned_value = %d\n", printf("%s"));
	printf(" // returned_value = %d\n", ft_printf("%s"));
	printf(" // returned_value = %d\n", printf("%s", NULL));
	printf(" // returned_value = %d\n", ft_printf("%s", NULL));

	printf(" // returned_value = %d\n", printf("%c"));
	printf(" // returned_value = %d\n", ft_printf("%c"));
	printf(" // returned_value = %d\n", printf("%c", "str"));
	printf(" // returned_value = %d\n", ft_printf("%c", "str"));

	return (0);
}
*/