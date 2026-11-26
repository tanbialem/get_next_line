*This project has been created as part of the 42 curriculum by tbiais-l.*

# get_next_line

## Description

`get_next_line` is a C function that reads from a file descriptor and returns
one line per call. It includes the newline character when one is present and
returns the final unterminated line at end-of-file. Once the input is exhausted,
or when a read or allocation fails, it returns `NULL`.

The project provides two variants:

- **Mandatory:** keeps buffered input for one file descriptor.
- **Bonus:** keeps separate buffered input for multiple file descriptors,
  using a static array with slots for descriptors from 0 through 1023.

The returned string is dynamically allocated; the caller must `free` it.
`BUFFER_SIZE` controls the maximum number of bytes requested in each `read`
call and defaults to `42`. Define it at compile time to use a different
positive size.

## Instructions

There is no Makefile or standalone executable in this repository. Compile the
source files together with a program that calls `get_next_line`.

For the mandatory version:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
  main.c get_next_line.c get_next_line_utils.c -o app
./app
```

For the bonus version, substitute the bonus source files:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
  main.c get_next_line_bonus.c get_next_line_utils_bonus.c -o app
./app
```

`main.c` in these examples is a caller you provide; the repository contains
the function and its helpers, not a `main` program. Include the corresponding
header (`get_next_line.h` or `get_next_line_bonus.h`) in the caller. For each
line, call `get_next_line(fd)`, use the returned string, then free it. Continue
until it returns `NULL`.

## Algorithm

Both variants use the same read-and-split algorithm:

1. Keep any bytes left over from the previous call in a persistent buffer.
2. Search that buffer for a newline. If there is none, call `read` for up to
   `BUFFER_SIZE` bytes and append the bytes read.
3. Repeat until a newline is buffered or `read` reaches end-of-file. A read
   error returns `NULL`.
4. If there is data, return the prefix through the first newline, if present.
   Save the remaining suffix for the next call. At end-of-file, return any
   remaining unterminated text; if there is no text left, return `NULL`.

This approach is suitable for lines of arbitrary length: it does not assume a
line fits in one read. The mandatory version stores one persistent buffer. The
bonus version indexes persistent buffers by file descriptor, so reads from
different descriptors can be interleaved without mixing their buffered text.

The algorithm uses **O(L)** memory for buffered content, where `L` is the
length of the current line plus any bytes read beyond its newline. Reading
requires O(L) input work, but appending each chunk allocates a new combined
string and copies the existing buffer. Consequently, a very long line can take
O(L² / BUFFER_SIZE) copying work in the worst case.

## Resources

- [`read(2)` — Linux manual page](https://man7.org/linux/man-pages/man2/read.2.html):
  behavior of the system call used to fetch input.
- [POSIX `read`](https://pubs.opengroup.org/onlinepubs/9799919799/functions/read.html):
  the portable specification for reading from a file descriptor.
- [GCC documentation](https://gcc.gnu.org/onlinedocs/): compiler options used
  in the build examples.

AI assistance was used to organize and write this README, including the
algorithm explanation and usage instructions. No AI-generated changes were
made to the C implementation as part of this documentation task.
