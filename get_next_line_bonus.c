/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ylaghrib <ylaghrib@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:57:37 by ylaghrib          #+#    #+#             */
/*   Updated: 2026/12/12 10:31:00 by ylaghrib         ###   ########.fr       */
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

int	get_line(int fd, char **leftover, char *buff)
{
	ssize_t	bytes_read;

	while (!ft_chr_line(*leftover))
	{
		bytes_read = read(fd, buff, BUFFER_SIZE);
		if (bytes_read == 0)
			break ;
		if (bytes_read == -1)
		{
			free(*leftover);
			*leftover = NULL;
			free(buff);
			return (0);
		}
		buff[bytes_read] = '\0';
		if (!handle_leftover(leftover, buff))
		{
			free(buff);
			return (0);
		}
	}
	free(buff);
	return (1);
}

int	trim_leftover(char **leftover, size_t i)
{
	char	*tmp;

	tmp = *leftover;
	*leftover = ft_strdup(tmp + i);
	free(tmp);
	if (!(*leftover))
		return (0);
	if ((*leftover)[0] == '\0')
	{
		free(*leftover);
		*leftover = NULL;
	}
	return (1);
}

char	*build_line(char **leftover)
{
	char	*line;
	size_t	i;

	i = 0;
	while ((*leftover)[i] && (*leftover)[i] != '\n')
		i++;
	if ((*leftover)[i] == '\n')
		i++;
	line = malloc(sizeof(char) * (i + 1));
	if (!line)
	{
		free(*leftover);
		*leftover = NULL;
		return (NULL);
	}
	ft_strlcpy(line, *leftover, i + 1);
	if (!trim_leftover(leftover, i))
	{
		free(line);
		return (NULL);
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*leftover[1048576];
	char		*buff;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1048576)
		return (NULL);
	buff = malloc(sizeof(char) * ((size_t)BUFFER_SIZE + 1));
	if (!buff)
	{
		free(leftover[fd]);
		leftover[fd] = NULL;
		return (NULL);
	}
	if (!get_line(fd, &leftover[fd], buff))
		return (NULL);
	if (!leftover[fd])
		return (NULL);
	return (build_line(&leftover[fd]));
}
