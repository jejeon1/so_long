/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jejeon <jejeon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 13:21:26 by jejeon            #+#    #+#             */
/*   Updated: 2025/08/11 16:54:17 by jejeon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

#define KEY_ESC 65307
#define KEY_W 25
#define KEY_A 38
#define KEY_S 39
#define KEY_D 40

static int	handle_interaction(t_game *game, int nx, int ny, char *next_out)
{
	char	next;

	next = game->map[ny][nx];
	if (next == '1')
		return (0);
	if (next == 'C')
	{
		game->c_count--;
		next = '0';
	}
	if (next == 'E')
	{
		if (game->c_count == 0)
			quit_game(game, 0);
	}
	*next_out = next;
	return (1);
}

static void	apply_move(t_game *game, int nx, int ny, char next_tile)
{
	char	restore;

	if (game->under_player == 'E')
		restore = 'E';
	else
		restore = '0';
	game->map[game->player_y][game->player_x] = restore;
	game->player_x = nx;
	game->player_y = ny;
	if (next_tile == 'E')
		game->under_player = 'E';
	else
		game->under_player = '0';
	game->map[ny][nx] = 'P';
	game->move_count++;
	print_moves(game->move_count);
	draw_map(game);
}

static void	try_move(t_game *game, int dx, int dy)
{
	int		nx;
	int		ny;
	char	next_tile;

	nx = game->player_x + dx;
	ny = game->player_y + dy;
	if (nx < 0 || ny < 0 || nx >= game->map_width || ny >= game->map_height)
		return ;
	if (!handle_interaction(game, nx, ny, &next_tile))
		return ;
	apply_move(game, nx, ny, next_tile);
}

int	on_key(int key, t_game *game)
{
	if (key == KEY_ESC || key == 27)
		quit_game(game, 0);
	else if (key == KEY_W || key == 'w')
		try_move(game, 0, -1);
	else if (key == KEY_S || key == 's')
		try_move(game, 0, 1);
	else if (key == KEY_A || key == 'a')
		try_move(game, -1, 0);
	else if (key == KEY_D || key == 'd')
		try_move(game, 1, 0);
	return (0);
}

int	on_close(t_game *game)
{
	quit_game(game, 0);
	return (0);
}
