*This project has been created as part of the 42 curriculum by umgajera.*
 
# get_next_line
 
## Description
 
**get_next_line** is a C function that returns one line at a time from a file descriptor. Each call to `get_next_line(fd)` returns the next line, including the terminating `\n` (except for a last line that has none), and returns `NULL` when there is nothing left to read or when an error occurs.
 
The goal of the project is to learn about **static variables**, file descriptors, `read()`, and careful dynamic memory management in C.
 
Main characteristics:
 
- Works on regular files and on standard input.
- Reads only as much as needed: it stops reading as soon as a `\n` is found.
- Works with any `BUFFER_SIZE` (1, 42, 9999, 10000000, ...).
- No global variables, no `lseek()`, no `libft`.
- Allowed external functions: `read`, `malloc`, `free`.
 
### Files
 
| File | Content |
|------|---------|
| `get_next_line.c` | `get_next_line()` and its static helpers (`write_line`, `extract`, `cut_line`) |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_strjoin`, `ft_substr`, `ft_strdup` |
| `get_next_line.h` | Prototypes and the default `BUFFER_SIZE` |
 
## Instructions
 
### Compilation
 
The project compiles with or without the `BUFFER_SIZE` flag. If it is not given, the default value defined in `get_next_line.h` (42) is used.
 
```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```
 
### Usage
 
Include the header and call the function in a loop until it returns `NULL`. The caller must free every returned line.
 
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
 
To read from standard input, use `fd = 0`.
 
### Testing
 
Try several buffer sizes (for example 1, 10, 42, 9999, 10000000) and these cases: empty file, file without a trailing `\n`, file with only `\n` characters, very long lines, standard input, and an invalid file descriptor. Check for leaks with:
 
```sh
valgrind --leak-check=full ./a.out
```
 
## Algorithm
 
The function keeps the data that was read but not yet returned in **one static pointer**, `content`, which survives between calls. Each call does three steps:
 
1. **`write_line`**: allocates a buffer of `BUFFER_SIZE + 1` bytes and calls `read()` repeatedly, appending each chunk to `content` with `ft_strjoin`. It stops as soon as `content` contains a `\n`, or when `read()` returns 0 (end of file). If `read()` fails (returns -1) or an allocation fails, it frees everything and returns `NULL`.
2. **`extract`**: copies the part of `content` from the start up to and including the first `\n` (or up to the end if there is no `\n`). This is the line returned to the caller. If `content` is empty, it returns `NULL`, which signals the end of the file.
3. **`cut_line`**: builds a new string with what remains after the returned line, frees the old `content`, and stores the remainder as the new `content`. When nothing remains, `content` becomes `NULL`, so all memory is released at the end of the file.
 
### Why this approach
 
- **A single static string** is the simplest way to keep the leftover bytes between calls without a global variable.
- **Stopping at the first `\n`** respects the subject's requirement to read as little as possible and never read the whole file at once. Leftover bytes from the last `read()` are kept for the next call, so nothing is lost or read twice.
- **Handling the end of file through `content`**: a last line without `\n` is returned as is, and the next call returns `NULL`.
- **Error handling**: every failure path frees the buffer and `content` and resets the static pointer to `NULL`, so a failure in one call cannot corrupt the next one.
 
### Trade-offs
 
Appending with `ft_strjoin` allocates a new string at each `read()`. For a very long line combined with a small `BUFFER_SIZE`, this causes many reallocations and is slower than a growing buffer or a linked list of chunks. It was chosen for its simplicity and clarity. Behavior is undefined, as allowed by the subject, if the file is modified while it is being read or if a binary file is read.
 
## Resources
 
### References
 
- `man 2 read`, `man 3 malloc`, `man 3 free`
- Static variables in C (storage duration and lifetime): cppreference, "Storage-class specifiers"
- File descriptors and standard input: `man 2 open`, `man 3 stdin`
- Valgrind documentation: https://valgrind.org/docs/manual/

### Use of AI
 
Ai to draft this README.
Ai to explain mishaps in the code and also ask some detailed questions.
It was not used to implement or test the C functions.
 
I reviewed, tested, and made sure I understand every change before keeping it. The core design of the project (the static buffer and the read, extract, and cut steps) is my own work.
 