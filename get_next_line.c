/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: umgajera <umgajera@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 13:48:04 by umgajera          #+#    #+#             */
/*   Updated: 2026/12/04 16:45:56 by umgajera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	char	*temp;
	size_t	i;
	size_t	len;

	temp = (char *)malloc(nmemb * size);
	if (!temp)
		return (NULL);
	i = 0;
	len = nmemb * size;
	while (i < len)
	{
		temp[i] = '\0';
		i++;
	}
	return ((void *)temp);
}

char	*get_next_line(int fd)
{
	int		byte_read;
	char	*buffer_box;

	buffer_box = ft_calloc(3 + 1, sizeof(char));
	if (buffer_box == NULL)
		return (NULL);
	byte_read = read(fd, buffer_box, 3);
	if (byte_read <= 0)
		return (NULL);
	return (buffer_box);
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
