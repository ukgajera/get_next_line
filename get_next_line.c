/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: umgajera <umgajera@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 13:48:04 by umgajera          #+#    #+#             */
/*   Updated: 2026/12/08 18:27:48 by umgajera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "get_next_line.h"

static char	*write_line(int fd, char *line)
{
	char	*buffer;
	char	*temp;
	ssize_t	byte;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free(line), NULL);
	byte = 1;
	while (byte > 0 && !ft_strchr(line, '\n'))
	{
		byte = read(fd, buffer, BUFFER_SIZE);
		if (byte < 0)
			return (free (buffer), free(line), NULL);
		buffer[byte] = '\0';
		temp = ft_strjoin(line, buffer);
		free(line);
		line = temp;
		if (!line)
			return (free(buffer), NULL);
	}
	free (buffer);
	return (line);
}

static char	*extract(char *line)
{
	size_t	length;

	if (!line || line[0] == '\0')
		return (NULL);
	length = 0;
	while (line[length] && line[length] != '\n')
		length++;
	if (line[length] == '\n')
		length++;
	return (ft_substr(line, 0, length));
}

static	char	*cut_line(char *line)
{
	char	*newline;
	char	*rest;
	size_t	began;

	if (!line)
		return (NULL);
	newline = ft_strchr(line, '\n');
	if (!newline || !newline[1])
	{
		free (line);
		return (NULL);
	}
	began = (newline - line) + 1;
	rest = ft_substr(line, began, ft_strlen(line) - began);
	free(line);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*content;
	char		*line;

	if (BUFFER_SIZE <= 0 || fd < 0)
		return (NULL);
	if (!content)
		content = ft_strdup("");
	if (!content)
		return (NULL);
	content = write_line(fd, content);
	if (!content)
		return (NULL);
	line = extract(content);
	if (!line)
	{
		free (content);
		content = NULL;
		return (NULL);
	}
	content = cut_line(content);
	return (line);
}

// int	main(void)
// {
// 	char	*line;

// 	int fd = open("input.txt", O_RDONLY);
// 	line = get_next_line(fd);
// 	int i = 4;
// 	while (i-- >= 0)
// 	{
// 		printf("%s\n", line);
// 		free(line);
// 		line = get_next_line(fd);
// 	}
// 	return (0);
// }
