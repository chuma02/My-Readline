# Welcome to My Readline
***

## Task
Implement a custom version of the readline function in C called my_readline.
The function reads one line at a time from a given file descriptor.
The challenge is to manage dynamic memory manually, handle partial reads,
 and correctly deal with newline and end-of-file conditions —
 all while respecting the strict constraints on allowed system calls and globals.

## Description
The my_readline function reads characters from a file descriptor (fd) until it encounters a newline ('\n')
 or reaches the end of the file (EOF).

The newline character is not included in the returned string.
Memory for the line is dynamically allocated and must be freed by the caller.
On success, it returns a pointer to the string.
On EOF (before reading any characters), it returns NULL.
The read size per system call is controlled by a global variable:
int READLINE_READ_SIZE;

You must also implement void init_my_readline() to initialize or reset your global variables,
 freeing any previously allocated buffers.

## Installation
Compile using the provided Makefile:

make

Rebuild from scratch:

make re

## Usage
int READLINE_READ_SIZE = 512;
int main(void) {
    int fd = open("file.txt", O_RDONLY);
    char *line;
    while ((line = my_readline(fd)) != NULL) {
        printf("%s\n", line);
        free(line);
    }
    close(fd);
    return 0;
}

./my_readline hello world # Output: hello world

### The Core Team


<span><i>Made at <a href='https://qwasar.io'>Qwasar SV -- Software Engineering School</a></i></span>
<span><img alt='Qwasar SV -- Software Engineering School's Logo' src='https://storage.googleapis.com/qwasar-public/qwasar-logo_50x50.png' width='20px' /></span>
