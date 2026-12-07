/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: umgajera <umgajera@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 13:46:34 by umgajera          #+#    #+#             */
/*   Updated: 2026/12/07 15:43:16 by umgajera         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s);
char	*ft_strchr(const char *s, int c);
char	*ft_strjoin(char *s1, char const *s2);
char	*ft_substr(char const *s, unsigned int start, size_t len);
char	*ft_strdup(const char *s);

size_t	ft_strlen(const char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i] != '\0')
		i++;
	return (i);
}

char	*ft_strchr(const char *s, int c)
{
	int	i;

	i = 0;
	if (!s)
		return (NULL);
	while (s[i] != '\0')
	{
		if (s[i] == (char)c)
			return ((char *)s + i);
		i++;
	}
	if ((char)c == '\0')
		return ((char *)s + i);
	return (NULL);
}

char	*ft_strjoin(char *s1, char const *s2)
{
	int		len;
	char	*temp;
	int		i;
	int		j;

	i = 0;
	len = ft_strlen(s1) + ft_strlen(s2);
	if (!s1 || !s2)
		return (NULL);
	temp = malloc (sizeof(char) * (len + 1));
	if (!temp)
		return (NULL);
	while (s1 && s1[i])
	{
		temp[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
		temp[i++] = s2[j++];
	temp[i] = '\0';
	free(s1);
	return (temp);
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t		size;
	size_t		actual_size;
	char		*sub;

	if (!s)
		return (NULL);
	size = ft_strlen(s);
	if (start >= size)
		return (ft_strdup(""));
	if (len > size - start)
		actual_size = size - start + 1;
	else
		actual_size = len + 1;
	sub = malloc(actual_size);
	if (sub == NULL)
		return (NULL);
	ft_strlcpy(sub, s + start, actual_size);
	return (sub);
}

char	*ft_strdup(const char *s)
{
	char	*tmpstr;
	int		size;
	int		i;

	if (!s)
		return (NULL);
	size = ft_strlen(s) + 1;
	tmpstr = (char *)malloc(size);
	if (!tmpstr)
		return (0);
	i = 0;
	while (i < size)
	{
		tmpstr[i] = s[i];
		i++;
	}
	tmpstr[i] = '\0';
	return (tmpstr);
}
