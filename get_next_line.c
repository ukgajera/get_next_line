/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: umgajera <umgajera@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 13:48:04 by umgajera          #+#    #+#             */
/*   Updated: 2026/12/07 17:02:46 by umgajera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"


static char	*write_line(int fd, char *line)
{
	char	*buffer;
	size_t	byte;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
	{
		free(buffer);
		return (NULL);
	}
	byte = 1;
	while (byte > 0 && !ft_strchr(line, '\n'))
	{
		byte = read(fd, buffer, BUFFER_SIZE);
		if (byte < 0)
		{
			free(buffer);
			free(line);
			return (NULL);
		}
		buffer[byte] = '\0';
		line = ft_strjoin(line, buffer);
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

char	*get_next_line(int fd)
{
	static char	*content;
	char		*line;

	if (BUFFER_SIZE <= 0 || fd < 0)
		return (NULL);
	content = write_line(fd, content);
	line = extract(content);
	return (line);
}

int	main()
{
	char	*linecheck;
	int		fd;
	int		count;

	linecheck = get_next_line(0);
	int	i = 2;
	while (linecheck &&  i-- > 0)
	{
		printf("%s", linecheck);
		free(linecheck);
		linecheck = get_next_line(0);
	}
	return (0);
}
