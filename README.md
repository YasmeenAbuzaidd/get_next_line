*This project has been created as part of the 42 curriculum by yabuzaid.*

# Get Next Line

## Description

Get Next Line is a C project developed as part of the 42 curriculum.

The goal of this project is to write a function that reads a file descriptor line by line, returning one line at each function call.

The function must handle different buffer sizes, manage memory dynamically, and preserve the remaining content between calls using a static variable.

This project helps develop a deeper understanding of file descriptors, the `read()` system call, static variables, memory allocation, pointers, strings, and memory management in C.

The final result is a reusable function called `get_next_line()` that can be used in future C projects.

## Project Overview

The project is based on reading data from a file descriptor and extracting one line at a time.

A line is returned when:
- A newline character (`\n`) is found.
- End of file (EOF) is reached and there is still data to return.

The function returns `NULL` when there is nothing left to read or when an error occurs.

A static variable is used to store the remaining content between function calls, allowing the function to continue reading from where it stopped.

## Function

### `get_next_line`

```c
char *get_next_line(int fd);
```

| Parameter | Description |
|---|---|
| `fd` | The file descriptor to read from. |

| Return Value | Description |
|---|---|
| `char *` | Returns the next line read from the file descriptor, including the newline character if present. |
| `NULL` | Returned when there is nothing left to read or an error occurs. |

## Helper Functions

The project uses helper functions to organize the reading, string manipulation, and memory management operations.

| Function | Description |
|---|---|
| `read_and_join` | Reads data from the file descriptor and joins it with the stored content. |
| `read_and_store` | Reads data into a buffer and stores the joined result. |
| `find_newline` | Searches for the newline character in a string. |
| `copy_cont` | Copies a specified number of characters from one string to another. |
| `len` | Calculates the length of a string. |
| `str_join` | Joins the stored content with the newly read buffer. |
| `make_line` | Allocates and creates the next line to be returned. |
| `update_leftover` | Updates the stored content after extracting a line. |
| `check_storage` | Checks whether more data needs to be read and handles EOF. |

## Instructions

### Compilation

The project uses a C compiler to compile the source files.

The `BUFFER_SIZE` macro determines how many bytes are read in each call to `read()`.

**Compile with the default buffer size:**

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c
```

**Compile with a custom buffer size:**

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

Different buffer sizes can be tested, such as:

```bash
-D BUFFER_SIZE=1
-D BUFFER_SIZE=42
-D BUFFER_SIZE=10000000
```

### Usage

Include the project header in your C file:

```c
#include "get_next_line.h"
```

Open a file and call `get_next_line()` repeatedly to read it line by line.

Example:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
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
## Resources

- [GeeksforGeeks – Static Variables in C](https://www.geeksforgeeks.org/c/static-variables-in-c/) — Understanding static variables and their lifetime.
- [Linux man-pages – read()](https://man7.org/linux/man-pages/man2/read.2.html) — Understanding the `read()` system call.
- AI tools were used as a learning aid to clarify concepts, troubleshoot issues, and support documentation.
