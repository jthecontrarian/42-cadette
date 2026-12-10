*This project has been created as part of the 42 curriculum by jelau.*

# get_next_line

## Description

**get_next_line** is a C function that reads a file descriptor and returns it **one line at a time**, each time it is called:

```c
char *get_next_line(int fd);
```

- Returns the next line from `fd`, including the terminating `\n` (if there is one).
- Returns `NULL` when there is nothing left to read (EOF) or when an error occurs.
- Works with files as well as standard input.
- The size of the read chunk is set at compile time with the `BUFFER_SIZE` macro, so the function must behave correctly for any positive value (1, 42, 69, 10000000, ...).

The goal of the project is to learn about **static variables**, **file descriptors**, `read()`, and **dynamic memory management** (no leaks, no double frees) in C.

### Files

| File | Content |
|------|---------|
| `get_next_line.h` | Prototypes, includes and the default `BUFFER_SIZE`|
| `get_next_line.c` | `get_next_line()` and its static helpers |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_strjoin`, `ft_strlcpy` |

## Instructions

### Compilation

Compile the files together with your own `main` (or test file), choosing the buffer size with `-D`:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

If `-D BUFFER_SIZE` is not given, the header falls back to a default of `69`.

### Usage

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

## Algorithm



The function keeps a static pointer, `stash`, that survives between calls. It holds every byte that has been read from the file descriptor but not yet returned to the caller. Each call to `get_next_line` does three things:

1. **Fill the stash** (`ft_read_to_stash` / `ft_fill_stash`): call `read()` with `BUFFER_SIZE` bytes at a time and append each chunk to `stash` until a `'\n'` shows up or `read()` returns `0` (EOF).
2. **Extract the line** (`ft_extract_line`): copy everything from the start of `stash` up to and including the first `'\n'` (or up to the end of the string if there is no newline) into a newly allocated string. This is what gets returned.
3. **Trim the stash** (`ft_trim_stash`): shift the bytes that come after the first `'\n'` to the front of `stash`, so they are available on the next call. If nothing remains, `stash` is freed and set to `NULL`.

```
stash before:  "abc\ndef\ngh"
line returned: "abc\n"
stash after:   "def\ngh"
```

### Edge cases

| Case | Behavior |
|------|----------|
| `fd < 0` or `BUFFER_SIZE <= 0` | Returns `NULL` immediately |
| `read()` fails (returns `-1`) | Stash is freed, returns `NULL` |
| Empty file / EOF with an empty stash | Returns `NULL` |
| Last line without a trailing `'\n'` | Returned as is; the next call returns `NULL` |
| A line that is just `"\n"` | Returned as `"\n"` |
| `malloc` failure | Everything allocated so far is freed, returns `NULL` |

## Resources

### References

- Ubuntu Linux manual. `man read` and `man open`
- [Makefile Tutorial](https://makefiletutorial.com/)
- [On file descriptors and read()](https://dev.to/aerrfig/get-next-line-a-42-project-to-learn-how-to-deal-with-file-descriptors-and-io-of-system-3652)
- [Detailed get next line guide by LAnnur-S](https://medium.com/@lannur-s/gnl-c3cff1ee552b)