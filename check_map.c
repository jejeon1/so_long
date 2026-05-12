/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jejeon <jejeon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 09:58:47 by jejeon            #+#    #+#             */
/*   Updated: 2025/08/09 11:26:47 by jejeon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	check_wall(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < game->map_height)
	{
		if ((int)ft_strlen(game->map[y]) != game->map_width)
			return (0);
		y++;
	}
	x = 0;
	while (x < game->map_width)
	{
		if (game->map[0][x] != '1' || game->map[game->map_height - 1][x] != '1')
			return (0);
		x++;
	}
	y = 0;
	while (y < game->map_height)
	{
		if (game->map[y][0] != '1' || game->map[y][game->map_width - 1] != '1')
			return (0);
		y++;
	}
	return (1);
}

int	player_xy(t_game *game, int x, int y)
{
	if (++game->p_count > 1)
		return (0);
	game->player_x = x;
	game->player_y = y;
	return (1);
}

static int	update_cell(t_game *game, int x, int y)
{
	char	c;

	c = game->map[y][x];
	if (c == '\0')
		return (0);
	if (c == 'P')
		return (player_xy(game, x, y));
	if (c == 'E' && ++game->e_count > 1)
		return (0);
	if (c == 'C')
		game->c_count++;
	else if (c != '0' && c != '1' && c != 'C' && c != 'E' && c != 'P')
		return (0);
	return (1);
}

int	check_pce(t_game *game)
{
	int	y;
	int	x;

	game->p_count = 0;
	game->e_count = 0;
	game->c_count = 0;
	y = 0;
	while (y < game->map_height)
	{
		x = 0;
		while (x < game->map_width)
		{
			if (!update_cell(game, x, y))
				return (0);
			x++;
		}
		y++;
	}
	return (game->p_count == 1 && game->e_count == 1 && game->c_count >= 1);
}

int	validate_map(t_game *game)
{
	if (!check_wall(game))
		return (write(2, "wall fail\n", 10), 0);
	if (!check_pce(game))
		return (write(2, "pce fail\n", 9), 0);
	if (!check_path(game))
		return (write(2, "path fail\n", 10), 0);
	return (1);
}
