/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jejeon <jejeon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 09:58:29 by jejeon            #+#    #+#             */
/*   Updated: 2025/08/09 12:13:39 by jejeon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	count_lines(const char *filename)
{
	int		fd;
	int		count;
	char	*line;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (0);
	count = 0;
	line = get_next_line(fd);
	while (line)
	{
		free(line);
		count++;
		line = get_next_line(fd);
	}
	close(fd);
	return (count);
}

static int	load_map(int fd, int lines, t_game *game)
{
	int		i;
	char	*line;

	i = 0;
	line = get_next_line(fd);
	while (line)
	{
		remove_newline(line);
		game->map[i++] = line;
		line = get_next_line(fd);
	}
	game->map[i] = NULL;
	game->map_height = lines;
	if (lines > 0)
		game->map_width = (int)ft_strlen(game->map[0]);
	return (1);
}

int	read_map(const char *filename, t_game *game)
{
	int	fd;
	int	lines;

	lines = count_lines(filename);
	if (lines <= 0)
		return (0);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (0);
	game->map = (char **)malloc(sizeof(char *) * (lines + 1));
	if (!game->map)
	{
		close(fd);
		return (0);
	}
	if (!load_map(fd, lines, game))
	{
		close(fd);
		return (0);
	}
	close(fd);
	return (1);
}
