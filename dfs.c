/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dfs.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jejeon <jejeon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 09:59:18 by jejeon            #+#    #+#             */
/*   Updated: 2025/08/11 16:53:48 by jejeon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	init_visited(t_game *game)
{
	int	i;
	int	j;

	game->visited = (int **)malloc(sizeof(int *) * game->map_height);
	if (!game->visited)
		return (0);
	i = 0;
	while (i < game->map_height)
	{
		game->visited[i] = (int *)malloc(sizeof(int) * game->map_width);
		if (!game->visited[i])
		{
			while (--i >= 0)
				free(game->visited[i]);
			free(game->visited);
			return (0);
		}
		j = 0;
		while (j < game->map_width)
			game->visited[i][j++] = 0;
		i++;
	}
	return (1);
}

void	ft_dfs(t_game *game, int y, int x)
{
	char	c;

	if (y < 0 || x < 0 || y >= game->map_height || x >= game->map_width)
		return ;
	if (game->visited[y][x])
		return ;
	c = game->map[y][x];
	if (c == '1' || c == '\n')
		return ;
	game->visited[y][x] = 1;
	if (c == 'C')
		game->collected++;
	if (c == 'E')
	{
		game->found_exit = 1;
		return ;
	}
	ft_dfs(game, y - 1, x);
	ft_dfs(game, y + 1, x);
	ft_dfs(game, y, x - 1);
	ft_dfs(game, y, x + 1);
}

int	check_path(t_game *game)
{
	int	ok;

	game->found_exit = 0;
	game->collected = 0;
	if (!init_visited(game))
		return (0);
	ft_dfs(game, game->player_y, game->player_x);
	ok = (game->found_exit && game->collected == game->c_count);
	free_visited(game);
	return (ok);
}
