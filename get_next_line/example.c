#include <stdlib.h>
#include <stdio.h>

static char	*ft_strchr(const char *s, int c)
{
	int	i;

	i = 0;
	while (s[i] != '\0')
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	if ((char)c == '\0')
		return ((char *)&s[i]);
	return (NULL);
}

int	main(void)
{
	printf("%s\n", ft_strchr("aaabbbccc\naaa", '\n'));
	return (0);
}