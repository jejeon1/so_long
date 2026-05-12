/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jejeon <jejeon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 09:59:47 by jejeon            #+#    #+#             */
/*   Updated: 2025/08/11 17:30:20 by jejeon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	free_map_only(t_game *game)
{
	int	i;

	i = 0;
	if (!game->map)
		return ;
	while (i < game->map_height && game->map[i])
		free(game->map[i++]);
	free(game->map);
	game->map = NULL;
}

void	quit_game(t_game *game, int code)
{
	if (game->img_wall)
		mlx_destroy_image(game->mlx, game->img_wall);
	if (game->img_floor)
		mlx_destroy_image(game->mlx, game->img_floor);
	if (game->img_player)
		mlx_destroy_image(game->mlx, game->img_player);
	if (game->img_collect)
		mlx_destroy_image(game->mlx, game->img_collect);
	if (game->img_exit)
		mlx_destroy_image(game->mlx, game->img_exit);
	free_all(game);
	exit(code);
}

void	free_visited(t_game *game)
{
	int	i;

	i = 0;
	if (!game->visited)
		return ;
	while (i < game->map_height)
	{
		free(game->visited[i]);
		game->visited[i] = NULL;
		i++;
	}
	free(game->visited);
	game->visited = NULL;
}

void	free_all(t_game *game)
{
	if (!game)
		return ;
	free_visited(game);
	free_map_only(game);
}
