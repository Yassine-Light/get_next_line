*This project has been created as part of the 42 curriculum by ylaghrib.*

# Get Next Line

## Description

**Get Next Line** is a C project whose goal is to program a function, `get_next_line()`, that returns one line at a time from a file descriptor.

```c
char *get_next_line(int fd);
```

- Repeated calls return the successive lines of the text pointed to by `fd`.
- The returned line includes the terminating `\n`, except at the end of a file that does not finish with a newline.
- It returns `NULL` when there is nothing left to read or when an error occurs.
- It works on regular files as well as on other file descriptors such as standard input.
- The size of the read buffer is set at compile time with `-D BUFFER_SIZE=n`.

The project introduces **static variables** in C, which let the function remember what it has already read between two calls.

### Files

| File | Purpose |
|------|---------|
| `get_next_line.c` | Main function and its internal helpers |
| `get_next_line_utils.c` | String and memory helper functions |
| `get_next_line.h` | Prototypes, includes and the default `BUFFER_SIZE` |
| `get_next_line_bonus.c` | Bonus: multiple file descriptors, one static variable |
| `get_next_line_utils_bonus.c` | Bonus helpers |
| `get_next_line_bonus.h` | Bonus header |


## Instructions

### Compilation

The project compiles with the usual flags, with or without an explicit buffer size:

```bash
# With a chosen buffer size
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c

# Without the flag (falls back to the default value defined in get_next_line.h)
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c
```

Bonus version:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c

# With the limit macro
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 -D FD_LIMIT=1024 get_next_line_bonus.c get_next_line_utils_bonus.c main.c

```

### Usage example

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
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
```


## Algorithm

The function keeps the data that was read but not yet returned in a **static variable** (the *leftover*), which persists between calls.

**On each call to `get_next_line(fd)`:**

1. **Validate** the input: `fd >= 0`, `BUFFER_SIZE > 0`. Otherwise return `NULL`.
2. **Read loop**: while the leftover does not contain a `\n`, call `read(fd, buffer, BUFFER_SIZE)` and append what was read to the stash. Stop when a newline is found or when `read` returns `0` (end of file). If `read` returns `-1`, free the leftover, set it to `NULL` and return `NULL`.
3. **Extract the line**: copy the leftover from its start up to and including the first `\n` (or up to the end if there is none) into a newly allocated string.
4. **Update the leftover**: keep only what comes after the returned line, freeing the old leftover. If nothing remains, the leftover is freed and set to `NULL`.
5. **Return** the extracted line, or `NULL` if the leftover was empty and nothing could be read.

**Why this approach:**

- A static leftover is the only way to remember leftover data between calls without global variables.
- The function reads only as much as needed: it stops reading as soon as a newline is in the leftover, instead of loading the whole file.
- Because the leftover is handled independently of `BUFFER_SIZE`, the same logic works whether the buffer is 1 byte (many `read` calls) or far larger than the file (one `read` call, the rest of the data stays in the leftover).

### Bonus

The bonus version supports **several file descriptors at once** using **only one static variable**: a static array of leftovers, indexed by file descriptor, so each fd keeps its own reading state. Calls can therefore alternate between fd 3, 4, 5, and so on without mixing their contents.

## Resources

### References

- `man 2 read`, `man 3 malloc`, `man 3 free`
- [Storage classes](https://en.cppreference.com/c/language/storage_duration)
- [Operating Systems: Three Easy Pieces](https://pages.cs.wisc.edu/~remzi/OSTEP/)

### Use of AI


Example format:

- *README.md*: AI was used to generate the structure of this document; and the content was adapted.
- *Theory*: AI was used to explain file descriptor theory and tables, why they were designed in that way.
