/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_game.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jejeon <jejeon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 10:10:32 by jejeon            #+#    #+#             */
/*   Updated: 2025/08/12 15:04:06 by jejeon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	*load_img(t_game *game, char *path)
{
	int		w;
	int		h;
	void	*img;

	img = mlx_xpm_file_to_image(game->mlx, path, &w, &h);
	if (!img)
	{
		write(2, "Error\nload fail\n", 16);
		quit_game(game, 1);
	}
	return (img);
}

static void	load_textures(t_game *game)
{
	game->img_wall = load_img(game, "img/wall.xpm");
	game->img_floor = load_img(game, "img/floor.xpm");
	game->img_player = load_img(game, "img/player.xpm");
	game->img_collect = load_img(game, "img/collect.xpm");
	game->img_exit = load_img(game, "img/exit.xpm");
}

static void	draw_tile(t_game *game, int x, int y)
{
	char	c;

	mlx_put_image_to_window(game->mlx, game->win, game->img_floor, \
				x * game->tile, y * game->tile);
	c = game->map[y][x];
	if (c == '1')
		mlx_put_image_to_window(game->mlx, game->win, \
		game->img_wall, x * game->tile, y * game->tile);
	else if (c == 'P')
		mlx_put_image_to_window(game->mlx, game->win, \
		game->img_player, x * game->tile, y * game->tile);
	else if (c == 'C')
		mlx_put_image_to_window(game->mlx, game->win, \
		game->img_collect, x * game->tile, y * game->tile);
	else if (c == 'E')
		mlx_put_image_to_window(game->mlx, game->win, \
		game->img_exit, x * game->tile, y * game->tile);
}

void	draw_map(t_game *game)
{
	int		y;
	int		x;

	y = 0;
	while (y < game->map_height)
	{
		x = 0;
		while (x < game->map_width)
		{
			draw_tile(game, x, y);
			x++;
		}
		y++;
	}
}

void	start_game(t_game *game)
{
	game->tile = 64;
	game->mlx = mlx_init();
	if (!game->mlx)
		return ;
	game->win = mlx_new_window(game->mlx, game->map_width * game->tile, \
		game->map_height * game->tile, "So Long");
	if (!game->win)
		return ;
	load_textures(game);
	draw_map(game);
	mlx_hook(game->win, 2, 1L << 0, on_key, game);
	mlx_hook(game->win, 17, 0, on_close, game);
	mlx_loop(game->mlx);
}
