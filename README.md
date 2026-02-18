A 42 School project that implements a function to read a line from a file descriptor.

## Description

**get_next_line** is a function that reads and returns a line from a file descriptor. Each successive call to the function returns the next line of the file, making it possible to read a text file one line at a time.

This project teaches:
- Static variables in C
- File descriptor manipulation
- Dynamic memory allocation
- Buffer management

## Function Prototype

```c
char *get_next_line(int fd);
```

### Parameters
- `fd`: The file descriptor to read from

### Return Value
- Returns the line that was read (including the terminating `\n` character, except at EOF)
- Returns `NULL` if there is nothing else to read or if an error occurred

## Features

- ✅ Reads from files, standard input, or any valid file descriptor
- ✅ Works with different `BUFFER_SIZE` values
- ✅ Handles multiple file descriptors simultaneously (bonus)
- ✅ Memory efficient with minimal leaks
- ✅ Single static variable implementation

## Compilation

### Mandatory Part

Compile with your desired `BUFFER_SIZE`:

```bash
gcc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

### Bonus Part

The bonus part handles multiple file descriptors at the same time:

```bash
gcc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c
```

## Usage Example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int fd;
    char *line;

    fd = open("test.txt", O_RDONLY);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

### Reading from Standard Input

```c
#include "get_next_line.h"
#include <stdio.h>

int main(void)
{
    char *line;

    while ((line = get_next_line(0)) != NULL)
    {
        printf("You entered: %s", line);
        free(line);
    }
    return (0);
}
```

## Files

### Mandatory
- `get_next_line.c` - Main function implementation
- `get_next_line_utils.c` - Helper functions
- `get_next_line.h` - Header file

### Bonus
- `get_next_line_bonus.c` - Bonus implementation with multiple fd support
- `get_next_line_utils_bonus.c` - Bonus helper functions
- `get_next_line_bonus.h` - Bonus header file

## Implementation Details

### Buffer Size

The `BUFFER_SIZE` macro determines how many bytes are read from the file descriptor in each `read()` call. It can be defined at compilation time:

```bash
gcc -D BUFFER_SIZE=1    # Read 1 byte at a time
gcc -D BUFFER_SIZE=42   # Read 42 bytes at a time
gcc -D BUFFER_SIZE=9999 # Read 9999 bytes at a time
```

### Static Variables

The function uses static variables to preserve data between successive calls, allowing it to:
- Keep track of leftover data from previous reads
- Handle cases where a buffer contains multiple lines
- Support multiple file descriptors simultaneously (bonus)

## Testing

Create a test file:
```bash
echo -e "Line 1\nLine 2\nLine 3" > test.txt
```

Compile and run:
```bash
gcc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
./gnl
```

### Edge Cases Tested
- ✅ Empty files
- ✅ Files with no newline at EOF
- ✅ Very long lines
- ✅ Different buffer sizes (1, 42, 9999, etc.)
- ✅ Multiple file descriptors (bonus)
- ✅ Invalid file descriptors
- ✅ Standard input

## Memory Management

Always remember to:
1. Free the returned line after use
2. Close file descriptors when done
3. Check for NULL returns (error or EOF)

```c
char *line = get_next_line(fd);
if (line)
{
    // Use the line
    free(line);
}
```

## Project Constraints

- Only one static variable allowed
- Cannot use `libft` library
- Must compile with `-Wall -Wextra -Werror`
- No global variables
- Helper functions should be in `get_next_line_utils.c`

## Author

**nandrian** - [nandrian@student.42antananarivo.mg](mailto:nandrian@student.42antananarivo.mg)

## License

This project is part of the 42 School curriculum.

---

*Note: This project was completed as part of the 42 School common core curriculum.*
