/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eratasoy <eratasoy@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 17:29:58 by eratasoy          #+#    #+#             */
/*   Updated: 2025/08/18 13:45:40 by eratasoy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

static char	*read_and_join(int fd, char *stored_data, int *bytes_read)
{
	char	*buffer;
	char	*temp;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	*bytes_read = read(fd, buffer, BUFFER_SIZE);
	if (*bytes_read <= 0)
	{
		free(buffer);
		return (stored_data);
	}
	buffer[*bytes_read] = '\0';
	if (!stored_data)
		stored_data = ft_strdup("");
	temp = ft_strjoin(stored_data, buffer);
	free(stored_data);
	free(buffer);
	if (!temp)
		return (NULL);
	return (temp);
}

static char	*fill_stored_data(int fd, char *stored_data)
{
	int	bytes_read;

	bytes_read = 1;
	while ((!stored_data || !ft_strchr(stored_data, '\n')) && bytes_read > 0)
	{
		stored_data = read_and_join(fd, stored_data, &bytes_read);
		if (!stored_data)
			return (NULL);
	}
	return (stored_data);
}

static char	*get_line_from_stored_data(char *stored_data)
{
	size_t	i;
	size_t	j;
	char	*line;

	if (!stored_data || stored_data[0] == '\0')
		return (NULL);
	i = 0;
	while (stored_data[i] && stored_data[i] != '\n')
		i++;
	if (stored_data[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = stored_data[j];
		j++;
	}
	line[i] = '\0';
	return (line);
}

static char	*update_stored_data(char *stored_data)
{
	size_t	i;
	char	*new_stored_data;

	if (!stored_data)
		return (NULL);
	i = 0;
	while (stored_data[i] && stored_data[i] != '\n')
		i++;
	if (!stored_data[i])
	{
		free(stored_data);
		return (NULL);
	}
	new_stored_data = ft_strdup(stored_data + i + 1);
	free(stored_data);
	if (new_stored_data && new_stored_data[0] == '\0')
	{
		free(new_stored_data);
		return (NULL);
	}
	return (new_stored_data);
}

char	*get_next_line(int fd)
{
	static char	*stored_data;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stored_data = fill_stored_data(fd, stored_data);
	if (!stored_data)
		return (NULL);
	line = get_line_from_stored_data(stored_data);
	stored_data = update_stored_data(stored_data);
	return (line);
}
