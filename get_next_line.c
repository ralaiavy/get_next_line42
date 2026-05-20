/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fralaiav <fralaiav@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/17 14:13:36 by fralaiav          #+#    #+#             */
/*   Updated: 2026/04/17 19:33:58 by fralaiav         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*extract_line(char **stash)
{
	char	*line;
	char	*new_stash;
	size_t	i;
	size_t	len;

	if (!*stash || !**stash)
		return (NULL);
	i = 0;
	while ((*stash)[i] && (*stash)[i] != '\n')
		i++;
	if ((*stash)[i] == '\n')
		len = i + 1;
	else
		len = i;
	line = ft_substr(*stash, 0, len);
	if (!line)
		return (NULL);
	if ((*stash)[i] == '\n')
		new_stash = ft_substr(*stash, i + 1, ft_strlen(*stash) - i);
	else
		new_stash = ft_substr(*stash, i, 0);
	free(*stash);
	*stash = new_stash;
	return (line);
}

static int	check_stash_allocation(char **stash, char *buffer)
{
	if (!*stash)
	{
		free(buffer);
		return (-1);
	}
	return (1);
}

static int	read_newline(char **stash, int fd)
{
	char	*buffer;
	int		bytes_read;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (-1);
	while (!ft_strchr(*stash, '\n'))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read <= 0)
		{
			free(buffer);
			if (bytes_read == 0)
				return (0);
			return (-1);
		}
		buffer[bytes_read] = '\0';
		*stash = ft_strjoin(*stash, buffer);
		if (check_stash_allocation(stash, buffer) == -1)
			return (-1);
	}
	free(buffer);
	return (1);
}

static int	read_error(int read_status, char **stash)
{
	if (read_status == -1)
	{
		free(*stash);
		*stash = NULL;
		return (1);
	}
	if (read_status == 0 && (!*stash || !**stash))
	{
		free(*stash);
		*stash = NULL;
		return (1);
	}
	return (0);
}

char	*get_next_line(int fd)
{
	static char	*stash = NULL;
	int			read_status;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	read_status = read_newline(&stash, fd);
	if (read_error(read_status, &stash))
		return (NULL);
	line = extract_line(&stash);
	if (line && stash && *stash == '\0')
	{
		free(stash);
		stash = NULL;
	}
	return (line);
}
