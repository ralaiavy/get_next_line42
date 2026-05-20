*This project has been created as part of the 42 curriculum by fralaiav.*

# get_next_line

> Reading a line from a file descriptor is way too tedious.

---

## Description

`get_next_line` is a C function that reads and returns one line at a time from a file descriptor. Each successive call returns the next line, making it possible to iterate through any file or standard input line by line without loading the entire content into memory.

The returned line includes the terminating `\n` character, except when the end of file is reached and the file does not end with `\n`. The function returns `NULL` when there is nothing left to read or when an error occurs.


---

## Algorithm

The approach is built around a **static stash** that persists between calls:

1. **Read into buffer** — `read()` fills a fixed-size buffer of `BUFFER_SIZE` bytes.
2. **Accumulate into stash** — the buffer is joined to the stash using `ft_strjoin`, building up content until a `\n` is found.
3. **Extract the line** — once a `\n` is detected (or EOF is reached), the portion up to and including `\n` is extracted with `ft_subzero` and returned.
4. **Save the remainder** — whatever comes after the `\n` is kept in the stash for the next call, avoiding redundant reads.

This design ensures that `read()` is called as infrequently as possible — only when the stash does not already contain a full line. It avoids reading the entire file upfront and handles any `BUFFER_SIZE` value correctly, whether `1`, `42`, or `10000000`.


---

## Instructions

### Compilation

```bash
# Standard version
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c


The project compiles with or without the `-D BUFFER_SIZE` flag. If omitted, a default value defined in the header is used.

### Usage example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

### Files

| File | Description |
|---|---|
| `get_next_line.c` | Mandatory version |
| `get_next_line_utils.c` | Helper functions (mandatory) |
| `get_next_line.h` | Shared header |

---

## Resources

- [C static variables — cppreference]
- [man 2 read — Linux manual]
- [File descriptors explained — GNU libc]

### AI usage

Claude (claude.ai) was used in this project for the following tasks:
- Reviewing and explaining bugs in the initial implementation (incorrect `ver` signature, misuse of `static`, wrong stash indexing in the bonus).
