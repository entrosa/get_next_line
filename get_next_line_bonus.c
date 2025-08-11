/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: brfialho <brfialho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 08:58:22 by brfialho          #+#    #+#             */
/*   Updated: 2025/08/11 13:50:57 by brfialho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*gnl_append(char **left, int fd, char *buffer)
{
	char	*new;
	char	*temp;
	int		i;

	if (!left[fd])
		left[fd] = ft_strdup("");
	if (!left[fd])
		return (0);
	new = ft_calloc(ft_strlen(left[fd]) + ft_strlen(buffer) + 1, sizeof(char));
	if (!new)
		return (0);
	i = 0;
	temp = left[fd];
	while (*temp)
		new[i++] = *temp++;
	temp = buffer;
	while (*temp)
		new[i++] = *temp++;
	ft_free(&left[fd]);
	ft_free(&buffer);
	left[fd] = new;
	return (new);
}

int	gnl_update_left(char **left, int fd, int start)
{
	char	*new;

	if (!*(left[fd] + start))
		return (ft_free(&left[fd]), 1);
	new = ft_strdup(left[fd] + start);
	ft_free(&left[fd]);
	if (!new)
		return (0);
	left[fd] = new;
	return (1);
}

char	*gnl_get_line(char **left, int fd)
{
	size_t	len;
	char	*line;
	int		i;

	len = gnl_eol(left[fd]);
	if (!len)
		len = ft_strlen(left[fd]);
	line = ft_calloc(len + 1, sizeof(char));
	if (!line)
		return (ft_free(&left[fd]), NULL);
	i = len;
	while (i--)
		line[i] = left[fd][i];
	if (!gnl_update_left(left, fd, len))
		return (NULL);
	return (line);
}

char	*gnl_read_to_left(char **left, int fd)
{
	char	*buffer;
	int		b_read;

	while (!gnl_eol(left[fd]))
	{
		buffer = ft_calloc(BUFFER_SIZE + 1, sizeof(char));
		if (!buffer)
			return (ft_free(&left[fd]), NULL);
		b_read = read(fd, buffer, BUFFER_SIZE);
		if (b_read < 0
			|| (!b_read && !left[fd])
			|| !gnl_append(left, fd, buffer))
			return (ft_free(&left[fd]), ft_free(&buffer), NULL);
		if (gnl_eol(left[fd]) || b_read < BUFFER_SIZE || (left[fd] && !b_read))
			return (gnl_get_line(left, fd));
	}
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*left[1024];

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (gnl_eol(left[fd]))
		return (gnl_get_line(left, fd));
	return (gnl_read_to_left(left, fd));
}
