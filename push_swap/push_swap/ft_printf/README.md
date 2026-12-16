*This project has been created as part of the 42 curriculum by jelau.*

# ft_printf

## Description

**ft_printf** is a function that treis to mimic the the <stdio.h> `printf()`. The goal is to build a static library, `libftprintf.a`.

The function prints the formatted output into standard output and returns the number of characters printed or `-1` on error. The project also uses variadic functions (`va_list`, `va_start`, `va_arg`, `va_end`) in order to take arbitrary number of arguments into the function. For printing hexadecimal and memory addresses, a converter function `ft_itoa_hex()` is used.

### Supported specifier

| Specifier | Output |
|-----------|--------|
| `%c` | A character |
| `%s` | A string or `(null)`|
| `%p` | A `void *` pointer in hexadecimal with the format `0x...` or `(nil)` |
| `%d` | A signed decimal integer |
| `%i` | A signed decimal integer |
| `%u` | An unsigned decimal integer |
| `%x` | An unsigned integer in lowercase hexadecimal |
| `%X` | An unsigned integer in uppercase hexadecimal |
| `%%` | A percent sign (to escape %) |

### Project structure

| File | Role |
|------|------|
| `ft_printf.h` | Public header: includes and all prototypes |
| `ft_printf.c` | `ft_printf()`, the specifier dispatcher, and the `%p`, `%x`, `%X` formatting helper |
| `ft_put_utils.c` | Output helpers: `ft_putchar`, `ft_putstr`, `ft_putnbr`, `ft_putnbr_unsigned` |
| `ft_str_utils.c` | String helpers: `ft_itoa_hex`, `ft_strlen`, `ft_strtoupper` |

## Instructions

### Compilation

Clone the repository, then run `make` to run the Makefile at the root of the repository to create `libftprintf.a`, the library.

```sh
git clone <repository_url> ft_printf
cd ft_printf
make
```

The library is built with the Makefile, which provides the required rules `NAME`, `all`, `clean`, `fclean` and `re`. The archive is created with `ar` at the root of the repository.

```bash
make          # builds libftprintf.a
make clean    # removes object files
make fclean   # removes object files and libftprintf.a
make re       # fclean and rebuild
```

### Usage

Include the header and link against the library:

```c
#include "ft_printf.h"

int main(void)
{
	ft_printf("This is %d.", 1337);
	return (0);
}
```

```bash
cc -Wall -Wextra -Werror main.c libftprintf.a -o a.out
./a.out
```

## Algorithm and data structure

### Algorithm

#### 1. String iterator (`ft_printf()`)

`ft_printf()` iterate through the 0th argument string from left to right:

1. If the current index is a normal character, it will be printed.
2. If the current index is `%` followed by another character that is not the null terminator `'/0'`, it is passed to `print_specifier()`, which selects the right handler for the supported specifier.
3. Every handler returns the number of characters it printed or `-1` on failure. `ft_printf()` adds each result to a running `count`, 
4. In the case the current index fails (`print_specifier()` returned -1), it will stop printing and return `-1`.
5. `count`, the number of printed characters is returned if there is no error.

#### 2. Decimal to hexadecimal conversion (`ft_itoa_hex()`)

The specifier `%x`, `%X` and `%p` uses this function which converts an integer into a newly allocated lowercase hexadecimal string. It is then converted to uppercase with `ft_strtoupper()` for `%X` and into memory format `0x...` for `%p`.

The number of hexadecimal digits in a integer n equals the number of times n can be  divided by 16 (integer division) before the result is less than 16, plus 1. The extra 1 is the final remaining value, which is itself one hex digit.

Once the number of digits is determined, we will use modulo to compute each digits starting from right to left.

```
.e.g.
	Take for example the conversion 1000(base 10) = 3E8(base 16)
	


		floor(1000 / 16) = 62	(62 >= 16, keep dividing)
		  floor(62 / 16) = 3	(3 < 16, stop)

		That is 2 divisions, plus 1 for the final digit = 3 hex digits.

		Special case: n = 0 needs no division (0 < 16), so the count is 
		0 + 1 = 1, which correctly gives the single digit "0".

 	We can conclude in general, for n >= 1, the number of digits = floor(log16(n)) + 1
```

As for actual conversion, we will use modulo to compute the each digits 
starting from right to left

```
e.g. (cont.)

	Working from right to left

	1000 (base 10) = 3E8 (base 16)

	1000 % 16 = 8	->	digits[8] = '8'

	1000 / 16 = 62
		62 % 16 = 14	-> digits[14] = 'E'
	
		62 / 16 = 3
		3 % 16 = 3	-> digits[3] = '3'
```

### Data structure

No complex data structure is needed: `ft_printf` processes its input in a single pass from left to right and keeps almost no state. Even when it fails in the middle of a string, it will just stop printing, and leave the printed characters as is.

For hexadecimal, malloc is used so that it is general enough and portable enough for the function to be reused. A fixed 17 bytes buffer is malloc'ed for the user to use in different manner. It is used in three specifiers, namely `%x`, `%X` and `%p`.

## Resources

- Ubuntu Linux manual. `man printf`
- [Makefile Tutorial](https://makefiletutorial.com/)
- [Gitbook for ft_printf by Simon Aeby (saeby) & Laura Fabbiano (lfabbian)](https://42-cursus.gitbook.io/guide/1-rank-01/ft_printf). For more detailed explanation on the different format specifiers and reason for `ft_printf()` to return an integer
- [geeksforgeeks.org](https://www.geeksforgeeks.org/c/c-program-for-decimal-to-hexadecimal-conversion/) guide to convert from decimal to hexidecimal.