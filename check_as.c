/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_as.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jejeon <jejeon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 10:00:39 by jejeon            #+#    #+#             */
/*   Updated: 2025/08/09 11:15:30 by jejeon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	check_ber(const char *s)
{
	size_t	n;

	n = ft_strlen(s);
	if (n < 4)
		return (0);
	if (s[n - 4] != '.' || s[n - 3] != 'b' \
		|| s[n - 2] != 'e' || s[n - 1] != 'r')
		return (0);
	return (1);
}

static int	path_clean(const char *s)
{
	while (*s)
	{
		if (*s == '\n' || *s == '\r' || *s == '\t')
			return (0);
		s++;
	}
	return (1);
}

void	check_as(int ac, char **av)
{
	if (ac != 2 || !path_clean(av[1]) || !check_ber(av[1]))
	{
		write(2, "Error\nBad args\n", 15);
		exit(1);
	}
}
