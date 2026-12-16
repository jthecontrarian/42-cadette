/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_put_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 19:03:32 by jelau             #+#    #+#             */
/*   Updated: 2026/12/13 17:25:49 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar(int fd, char c)
{
	write(fd, &c, 1);
	return (1);
}

int	ft_putstr(int fd, char *s)
{
	int	len;

	if (!s)
		s = "(null)";
	len = 0;
	while (s[len] != '\0')
		len++;
	write(fd, s, len);
	return (len);
}

int	ft_putnbr(int fd, int n)
{
	int	len;

	len = 0;
	if (n == -2147483648)
	{
		ft_putstr(fd, "-2147483648");
		return (11);
	}
	if (n < 0)
	{
		ft_putchar(fd, '-');
		len++;
		n = -n;
	}
	if (n >= 10)
		len += ft_putnbr(fd, n / 10);
	ft_putchar(fd, n % 10 + '0');
	len++;
	return (len);
}

int	ft_putnbr_unsigned(int fd, unsigned int n)
{
	int	count;

	count = 0;
	if (n >= 10)
		count += ft_putnbr_unsigned(fd, n / 10);
	count += ft_putchar(fd, (n % 10) + '0');
	return (count);
}
