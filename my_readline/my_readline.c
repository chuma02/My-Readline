#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>

int READLINE_READ_SIZE = 512;
char *storage = NULL;

void init_my_readline(void)
{
    if (storage)
    {
        free(storage);
        storage = NULL;
    }
}

static char *my_strjoin(char *s1, char *s2)
{
    if (!s1 && !s2) return NULL;
    int len1 = s1 ? strlen(s1) : 0;
    int len2 = s2 ? strlen(s2) : 0;
    char *res = malloc(len1 + len2 + 1);
    if (!res) return NULL;
    if (s1) strcpy(res, s1);
    if (s2) strcpy(res + len1, s2);
    res[len1 + len2] = '\0';
    free(s1);
    return res;
}

char *my_readline(int fd)
{
    char buffer[READLINE_READ_SIZE + 1];
    char *newline;
    ssize_t bytes;
    char *line;

    while (1)
    {
        if (storage && (newline = strchr(storage, '\n')))
        {
            size_t len = newline - storage;
            line = malloc(len + 1);
            if (!line) return NULL;
            strncpy(line, storage, len);
            line[len] = '\0';
            memmove(storage, newline + 1, strlen(newline + 1) + 1);
            return line;
        }

        bytes = read(fd, buffer, READLINE_READ_SIZE);
        if (bytes <= 0)
            break;

        buffer[bytes] = '\0';
        storage = my_strjoin(storage, buffer);
        if (!storage)
            return NULL;
    }

    if (storage && *storage)
    {
        line = strdup(storage);
        free(storage);
        storage = NULL;
        return line;
    }

    free(storage);
    storage = NULL;
    return NULL;
}
