/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jejeon <jejeon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 09:57:29 by jejeon            #+#    #+#             */
/*   Updated: 2025/08/11 16:18:52 by jejeon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <mlx.h>

typedef struct s_game
{
	char	**map;
	int		map_width;
	int		map_height;
	int		p_count;
	int		e_count;
	int		c_count;
	int		move_count;
	char	under_player;
	int		player_x;
	int		player_y;
	int		found_exit;
	int		collected;
	int		**visited;
	void	*mlx;
	void	*win;
	void	*img_wall;
	void	*img_floor;
	void	*img_player;
	void	*img_collect;
	void	*img_exit;
	int		tile;
}	t_game;

char	*get_next_line(int fd);
size_t	ft_strlen(const char *s);
void	*ft_memset(void *b, int c, size_t len);
void	remove_newline(char *s);
int		count_lines(const char *filename);
int		read_map(const char *filename, t_game *game);
int		validate_map(t_game *game);
void	check_as(int ac, char **av);
int		check_wall(t_game *game);
int		check_pce(t_game *game);
int		player_xy(t_game *game, int x, int y);
int		check_path(t_game *game);
void	ft_dfs(t_game *game, int y, int x);
void	free_all(t_game *game);
void	free_visited(t_game *game);
void	start_game(t_game *game);
int		on_key(int keycode, t_game *game);
int		on_close(t_game *game);
void	quit_game(t_game *game, int code);
void	draw_map(t_game *game);
void	ft_putnbr(int n);
void	print_moves(int n);

#endif