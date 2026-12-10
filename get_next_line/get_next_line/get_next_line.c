/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jelau <jelau@student.42kl.edu.my>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 13:54:51 by jelau             #+#    #+#             */
/*   Updated: 2026/12/10 14:49:12 by jelau            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

/*
{data}{'\n'}{remainder}{'\0'} -> {data}{'\n'}
"aaabbbccc\naa" -> "aaabbbccc\n"
"\n" -> "\n"
"aaabbbccc\n" -> "\n"
"" -> NULL
*/
static char	*ft_extract_line(char *s)
{
	char	*line;
	size_t	len;

	if (!s || s[0] == '\0')
		return (NULL);
	len = 0;
	while (s[len] != '\0' && s[len] != '\n')
		len++;
	if (s[len] == '\n')
		len++;
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	ft_strlcpy(line, s, len + 1);
	return (line);
}

/*
{data}{'\n'}{remainder}{'\0'} -> {remainder}{'\0'}
"abc\nab" -> "ab"
"abc\n" -> NULL
"\n" -> NULL
"abc" -> NULL
"abc\nABC" -> "ABC"
"abc\nABC\nabc" -> "ABC\nabc"

- This function move the bytes from the remainder portion to the front and null 
	terminate it.
- This function works only on malloc'ed strings.
- The first newline is treated as the delimiter, subsequent newlines are
	treated as part of the remainder.
- We ptr++ because ft_strchr() returns the address of the first newline. We want
	to copy the data from the character after the first newline. 
*/
static char	*ft_trim_stash(char *s)
{
	char	*ptr;
	size_t	i;

	if (!s)
		return (NULL);
	ptr = ft_strchr(s, '\n');
	if (ptr == 0 || ptr[1] == '\0')
	{
		free(s);
		return (NULL);
	}
	ptr++;
	i = 0;
	while (ptr[i] != '\0')
	{
		s[i] = ptr[i];
		i++;
	}
	s[i] = '\0';
	return (s);
}

/*
Description:
	Calls read() on fd repeatedly, appending each chunk to stash, until stash
	contains a '\n' or read() returns 0 (EOF).

Returns:
	Put the given "buffer" into stash.

Variables:
	buffer: the chunk of malloc'ed space to store bytes from read(). chunks are
		concat into stash until the first '\n' is observerd or until EOF.
*/
static char	*ft_fill_stash(int fd, char *stash, char *buffer)
{
	char	*temp;
	ssize_t	bytes_read;

	bytes_read = 1;
	while (bytes_read > 0 && ft_strchr(buffer, '\n') == 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free(stash);
			return (NULL);
		}
		buffer[bytes_read] = '\0';
		temp = ft_strjoin(stash, buffer);
		free(stash);
		stash = temp;
		if (!stash)
			return (NULL);
	}
	return (stash);
}

/*
Description:
	Allocates the buffer, fills the stash till we have a '\n' or reach EOF.

Returns:
	Returns the updated stash. 
	NULL at EOF or on error.

Variables:
	buffer: the chunk of malloc'ed space to store bytes from read(). chunks are
		concat into stash until the first '\n' is observerd or until EOF.

The first `if (!stash)` condition is for ft_strchr() and ft_strjoin() later
as they cannot take in NULL as a parameter.
*/
static char	*ft_read_to_stash(int fd, char *stash)
{
	char	*buffer;

	if (!stash)
	{
		stash = malloc(1);
		if (!stash)
			return (NULL);
		stash[0] = '\0';
	}
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
	{
		free(stash);
		return (NULL);
	}
	buffer[0] = '\0';
	stash = ft_fill_stash(fd, stash, buffer);
	free(buffer);
	return (stash);
}

/*
Description:
	Get the next line (string ending with '\n') from file.

Returns:
	The next line from fd, including the terminating '\n' (if any).
	NULL at EOF or on error.

Variables:
	line: the actual string from file ending with '\n'.
	stash: a presistent string that chunks of data is appended into, also
		serve a dual purpose of keeping the leftover text for the next line.
*/
char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = ft_read_to_stash(fd, stash);
	if (!stash)
		return (NULL);
	line = ft_extract_line(stash);
	stash = ft_trim_stash(stash);
	return (line);
}

/*
// #include <stdio.h>
// #include <fcntl.h> // Defines O_RDONLY and open()

// int	main(void)
// {
// 	int		fd;
// 	char	*line;

//  // open() Returns: >3 (number goes up as number of opened file increase). 
//  // 0, 1 and 2 are stdin, stdout and stderr, -1 on error.
// 	fd = open("../test.txt", O_RDONLY); 
// 	line = get_next_line(fd);
// 	while (line)
// 	{
// 		printf("%s", line);
// 		free(line);
// 		line = get_next_line(fd);
// 	}
// 	close(fd);

// // 	// // ft_extract_line() tests
// // 	// printf("1=%s\n", ft_extract_line("abc\nab")); // "abc\n"
// // 	// printf("3=%s\n", ft_extract_line("abc\n")); // "abc\n"
// // 	// printf("2=%s\n", ft_extract_line("\n" )); // "\n"
// // 	// printf("4=%s\n", ft_extract_line("")); // NULL
// // 	// printf("5=%s\n", ft_extract_line("abc\nabc\nab")); // "abc\n"

// // 	// // // ft_trim_stash() tests
// // 	// char	*str;

// // 	// str = malloc(6);
// // 	// ft_strlcpy(str, "abc\na", 6);
// // 	// printf("1=%s\n", ft_trim_stash(str)); // "a"
// // 	// free(str);

// // 	// str = malloc(5);
// // 	// ft_strlcpy(str, "abc\n", 5);
// // 	// printf("2=%s\n", ft_trim_stash(str)); // NULL

// // 	// str = malloc(2);
// // 	// ft_strlcpy(str, "\n", 2);
// // 	// printf("3=%s\n", ft_trim_stash(str)); // NULL

// // 	// str = malloc(3);
// // 	// ft_strlcpy(str, "abc", 3);
// // 	// printf("4=%s\n", ft_trim_stash(str)); // NULL

// // 	// str = malloc(12);
// // 	// ft_strlcpy(str, "abc\nABC\nabc", 12);
// // 	// printf("5=%s\n", ft_trim_stash(str)); // "ABC\nabc"
// // 	// free(str);

// 	return (0);
// }


// int main()
// {
// 	int fd;
// 	char *line;
	
// 	fd = open("../test.txt", O_RDONLY);
// 	printf("fd=%d\n", fd);
// 	line = get_next_line(fd);
// 	while (line != 0)
// 	{
// 		printf("%s", line);
// 		free(line);
// 		line = get_next_line(fd);
// 	}
// 	close(fd);
//  return (0);
// }


// int main()
// {
// 	char *line;
	
// 	line = get_next_line(0);
// 	while (line != 0)
// 	{
// 		printf("%s", line);
// 		free(line);
// 		line = get_next_line(0);
// 	}
// 	return (0);
// }
*/
