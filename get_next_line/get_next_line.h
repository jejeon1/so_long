/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jejeon <jejeon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 16:11:33 by jejeon            #+#    #+#             */
/*   Updated: 2025/08/06 16:55:40 by jejeon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1
# endif

char	*get_next_line(int fd);
char	*read_and_store(int fd, char *line);
char	*new_line(char *line);
char	*ft_get_next_line(char *line);
char	*ft_strchr(const char *str, int c);
char	*ft_strjoin(char *line, char *buf);
char	*ft_init_line(void);

#endif