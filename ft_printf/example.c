#include <stdio.h>
#include <stdarg.h> // to use va_list

int sum(int count, ...)
{
	va_list	args;
	int		total;

	total = 0;

	//Initialize va_list
	va_start(args, count);

	// Retrieve the arguments
	for (int i = 0; i < count; i++)
	{
		total += va_arg(args, int);
	}

	// clean up, just convention, not necessary.
	va_end(args);
	
	return (total);
}

int	main(void)
{
	printf("Sum = %d\n", sum(3, 10, 10, 10)); // 0th element is the number of element as it doesnt knwo how many argument is provided
	return (0);
}