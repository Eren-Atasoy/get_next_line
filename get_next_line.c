#include "get_next_line.h"

char *fill_storage(int fd, char *storage)
{
    char *buffer;
    char *temp;
    int bytes_read;

    buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
    if (!buffer)
        return NULL;

    if (!storage)
        storage = ft_strdup("");
    if (!storage)
    {
        free(buffer);
        return NULL;
    }

    bytes_read = 1;
    while (!ft_strchr(storage, '\n') && bytes_read > 0)
    {
        bytes_read = read(fd, buffer, BUFFER_SIZE);
        if (bytes_read < 0)
        {
            free(storage);
            free(buffer);
            return NULL;
        }
        buffer[bytes_read] = '\0';
        temp = ft_strjoin(storage, buffer);
        free(storage);
        if (!temp)
        {
            free(buffer);
            return NULL;
        }
        storage = temp;
    }
    free(buffer);
    return storage;
}

char *update_storage(char *storage)
{
    size_t i = 0;
    char *new_storage;

    if (!storage)
        return NULL;

    while (storage[i] && storage[i] != '\n')
        i++;

    if (!storage[i]) // '\n' bulunamadıysa
    {
        free(storage);
        return NULL;
    }

    new_storage = ft_strdup(storage + i + 1);
    free(storage);

    if (new_storage && new_storage[0] == '\0')
    {
        free(new_storage);
        return NULL;
    }

    return new_storage;
}

char *get_line_from_storage(char *storage)
{
    size_t i = 0;
    char *line;

    if (!storage || storage[0] == '\0')
        return NULL;

    while (storage[i] && storage[i] != '\n')
        i++;

    if (storage[i] == '\n')
        i++;

    line = malloc(i + 1);
    if (!line)
        return NULL;

    for (size_t j = 0; j < i; j++)
        line[j] = storage[j];

    line[i] = '\0';
    return line;
}

char *get_next_line(int fd)
{
    static char *storage;
    char *line;

    if (fd < 0 || BUFFER_SIZE <= 0)
        return NULL;

    storage = fill_storage(fd, storage);
    if (!storage)
        return NULL;

    line = get_line_from_storage(storage);
    storage = update_storage(storage);

    return line;
}

