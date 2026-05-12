/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jejeon <jejeon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 16:34:14 by jejeon            #+#    #+#             */
/*   Updated: 2025/08/06 16:56:09 by jejeon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include "so_long.h"

char	*ft_strchr(const char *str, int c)
{
	if (!str)
		return (NULL);
	while (*str)
	{
		if ((unsigned char)*str == (unsigned char)c)
			return ((char *)str);
		str++;
	}
	if (c == '\0')
		return ((char *)str);
	return (NULL);
}

char	*ft_strjoin(char *line, char *buf)
{
	size_t	i;
	size_t	j;
	char	*str;

	if (!line)
		line = ft_init_line();
	if (!line || !buf)
		return (NULL);
	str = malloc((ft_strlen(line) + ft_strlen(buf) + 1) * sizeof(char));
	if (!str)
		return (free(line), NULL);
	i = 0;
	while (line[i])
	{
		str[i] = line[i];
		i++;
	}
	j = 0;
	while (buf[j])
		str[i++] = buf[j++];
	str[i] = '\0';
	free(line);
	return (str);
}

char	*ft_init_line(void)
{
	char	*line;

	line = malloc(1);
	if (!line)
		return (NULL);
	line[0] = '\0';
	return (line);
}
