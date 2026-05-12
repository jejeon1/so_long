/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jejeon <jejeon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 10:00:54 by jejeon            #+#    #+#             */
/*   Updated: 2025/08/09 11:33:21 by jejeon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	main(int ac, char **av)
{
	t_game	game;

	ft_memset(&game, 0, sizeof(t_game));
	check_as(ac, av);
	if (!read_map(av[1], &game))
		return (write(2, "Error\nFail read map\n", 20), 1);
	if (!validate_map(&game))
		return (write(2, "Error\nInvalid map\n", 19), free_all(&game), 1);
	start_game(&game);
	free_all(&game);
	return (0);
}
