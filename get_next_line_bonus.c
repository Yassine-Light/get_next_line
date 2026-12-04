/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ylaghrib <ylaghrib@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:57:37 by ylaghrib          #+#    #+#             */
/*   Updated: 2026/12/01 11:45:06 by ylaghrib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	handle_leftover(char **leftover, char *buff)
{
	char	*tmp;

	if (!(*leftover))
	{
		*leftover = ft_strdup(buff);
		if (!(*leftover))
			return (0);
		return (1);
	}
	tmp = *leftover;
	*leftover = ft_strjoin(*leftover, buff);
	free(tmp);
	if (!(*leftover))
		return (0);
	return (1);
}

int	get_line(int fd, char **leftover)
{
	ssize_t	bytes_read;
	char	*buff;

	buff = malloc(sizeof(char) * ((size_t)BUFFER_SIZE + 1));
	if (!buff)
		return (free(*leftover), *leftover = NULL, 0);
	while (!ft_chr_line(*leftover))
	{
		bytes_read = read(fd, buff, BUFFER_SIZE);
		if (bytes_read == 0)
			break ;
		if (bytes_read == -1)
		{
			free(*leftover);
			*leftover = NULL;
			return (free(buff), 0);
		}
		buff[bytes_read] = '\0';
		if (!handle_leftover(leftover, buff))
			return (free(buff), 0);
	}
	return (free(buff), 1);
}

char	*build_line(char **leftover)
{
	char	*line;
	char	*tmp;
	size_t	i;

	i = 0;
	while ((*leftover)[i] && (*leftover)[i] != '\n')
		i++;
	if ((*leftover)[i] == '\n')
		i++;
	line = malloc(sizeof(char) * (i + 1));
	if (!line)
		return (free(*leftover), *leftover = NULL, NULL);
	ft_strlcpy(line, *leftover, i + 1);
	tmp = *leftover;
	*leftover = ft_strdup(tmp + i);
	free(tmp);
	if (!(*leftover))
		return (free(line), NULL);
	if ((*leftover)[0] == '\0')
	{
		free(*leftover);
		*leftover = NULL;
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*leftover[FD_LIMIT];

	if (fd < 0 || BUFFER_SIZE <= 0 || FD_LIMIT <= 0 || fd >= FD_LIMIT)
		return (NULL);
	if (!get_line(fd, &leftover[fd]))
		return (NULL);
	if (!leftover[fd])
		return (NULL);
	return (build_line(&leftover[fd]));
}
