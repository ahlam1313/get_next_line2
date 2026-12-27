*This project has been created as part of the 42 curriculum by aamadine.*

<div align="center">

# get_next_line

**A function that reads a file descriptor line by line.**

</div>

---

## Table of Contents

- [Description](#description)
- [Instructions](#instructions)
  - [Compilation](#compilation)
  - [Usage](#usage)
  - [Bonus: multiple file descriptors](#bonus-multiple-file-descriptors)
- [Algorithm](#algorithm)
  - [Justification](#justification)
  - [Design choices](#design-choices)
- [Resources](#resources)

---

## Description

**`get_next_line`** is a 42 School project that implements a function to read a file descriptor one line at a time.

\`\`\`c
char	*get_next_line(int fd);
\`\`\`

Every call either finds a line already waiting in the stash, or reads additional `BUFFER_SIZE` chunks until one is complete.

The return value follows one simple contract: the line read (newline included, unless the file ends without one), or `NULL` once there is nothing left to read or an error occurs.

This function relies on the following concepts:

| Concept | Why it matters here |
|---|---|
| **System calls** | `read()` is the bridge between your program (user space) and the kernel. |
| **File descriptors** | The number the kernel gives you to refer to an open file. |
| **`static` variables** | Preserves data across calls. |
| **Buffered reading** | Reading in fixed-size chunks (`BUFFER_SIZE`) instead of all at once, so `BUFFER_SIZE` can be tuned independently of line length. |

## Instructions

### Compilation

Compile with:

\`\`\`bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=n get_next_line.c get_next_line_utils.c main.c
\`\`\`

`-D BUFFER_SIZE=n` sets the size of each `read()` call to `n` bytes; the project also compiles **without** this flag, falling back to the default of 42 defined in the header.

The bonus part compiles the same way, using its own files:

\`\`\`bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=n get_next_line_bonus.c get_next_line_utils_bonus.c main.c
\`\`\`

### Usage

Example of how to test it:

\`\`\`c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("some_file.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
\`\`\`

> **Note:** The caller is responsible for freeing each returned line.

### Bonus: multiple file descriptors

The mandatory version only supports reading one file descriptor at a time. The bonus solves this: it allows reading from several file descriptors in any order, without losing track of each one's progress.

\`\`\`c
line_a = get_next_line(fd_a);
line_b = get_next_line(fd_b);
line_a = get_next_line(fd_a);
\`\`\`

## Algorithm

`get_next_line` reads from `fd` in chunks of up to `BUFFER_SIZE` bytes via `read()` and joins chunks into a `static` heap string (**stash**) preserved across calls (`stash[SIZE]` in the bonus version to track each file descriptor separately).

1. **Read until `\n`, EOF, or error:** If `stash` does not already contain `\n`, loop calling `read(fd, buff, BUFFER_SIZE)` and joining each chunk onto `stash` until `\n` is present, `read()` returns `0` (end of file), or `read()` returns `< 0` (error).
2. **Extract one line:** Allocate and return a string from the start of `stash` through the first `\n`, or through the end of `stash` at EOF when no `\n` is present; return `NULL` if nothing remains or an error occurred.
3. **Advance the stash:** Keep characters after `\n` in a newly allocated `stash` and free the previous one; if no characters remain or an error occurs, free allocated memory and set the `stash` pointer to `NULL`.

### Justification

- **Minimal reading:** Stops reading as soon as `\n` or EOF is reached instead of loading the entire file at once.
- **Any `BUFFER_SIZE`:** A `static` heap stash keeps partial lines and trailing bytes across calls whether `BUFFER_SIZE` is smaller or larger than a line.

### Design choices

- **Chunked `read()` calls instead of single-byte reads:** Each `read()` crosses from user space into kernel space; reading `BUFFER_SIZE` bytes per call reduces syscall overhead while still stopping early once `\n` is reached.
- **No `lseek()`:** Forbidden by the subject, and unnecessary because the kernel tracks each open descriptor's offset automatically between `read()` calls.
- **Function-scoped `static` instead of globals:** Keeps state across calls without exposing global variables, and guarantees zero-initialization (`NULL`) before the first call.
- **One `static` array in the bonus (`stash[SIZE]`):** `SIZE` comes from `FD_MAX`. Its maximum accepted value is 1048576, which is also the default. This keeps each descriptor's data separate, and out-of-range `fd` values are rejected.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`.
- **Use of AI:** An AI assistant was used as a learning and review tool throughout this project. It was used to:
  - Explain the underlying systems concepts needed to understand the project.
  - Reason through specific edge cases.
  - Help me draft this README.
\`\`\`
