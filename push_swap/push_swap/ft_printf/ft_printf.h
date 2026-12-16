/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 11:48:06 by jelau             #+#    #+#             */
/*   Updated: 2026/12/13 17:27:21 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <unistd.h>
# include <stddef.h>
# include <stdarg.h>
# include <stdlib.h>

int		ft_printf(const char *str, ...);
int		ft_fdprintf(int fd, const char *str, ...);
int		ft_putchar(int fd, char c);
int		ft_putstr(int fd, char *s);
int		ft_putnbr(int fd, int n);
int		ft_putnbr_unsigned(int fd, unsigned int n);
char	*ft_itoa_hex(size_t n);
void	ft_strtoupper(char *s);

#endif