/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brfialho <brfialho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 20:14:15 by brfialho          #+#    #+#             */
/*   Updated: 2025/08/11 13:48:22 by brfialho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <fcntl.h>
# include <unistd.h>

typedef struct s_gnl
{
	char	*line;
	int		eol;
	int		b_read;
}	t_gnl;

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif 

void	*ft_calloc(size_t nmemb, size_t size);

char	*gnl_append(char **left, int fd, char *buffer);
char	*gnl_read_to_left(char **left, int fd);
char	*gnl_get_line(char **left, int fd);
char	*get_next_line(int fd);
char	*ft_strdup(char	*s);

size_t	ft_strlen(char *s);

int		gnl_eol(char *s);
int		ft_free(char **s);
int		gnl_update_left(char **left, int fd, int start);

#endif