/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ylaghrib <ylaghrib@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:57:37 by ylaghrib          #+#    #+#             */
/*   Updated: 2026/11/28 16:16:33 by ylaghrib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	handle_leftover(char **leftover, char *buff)
{
	char		*tmp;

	if (!(*leftover))
	{
		*leftover = ft_strdup(buff);
		if (!(*leftover))
			return (free(*leftover), 0);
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
	ssize_t		bytes_read;
	char		*buff;

	buff = malloc((size_t)(sizeof(char) * (BUFFER_SIZE + 1)));
	if (!buff)
		return (0);
	while (!ft_chr_line(*leftover))
	{
		bytes_read = read(fd, buff, BUFFER_SIZE);
		if (bytes_read == 0)
			break ;
		if (bytes_read == -1)
			return (free(*leftover), free(buff), 0);
		buff[bytes_read] = '\0';
		if (!handle_leftover(leftover, buff))
			return (free(buff), 0);
	}
	return (free(buff), 1);
}

char	*build_line(char **leftover)
{
	char		*line;
	char		*tmp;
	size_t		i;

	i = 0;
	while ((*leftover)[i] && (*leftover)[i] != '\n')
		i++;
	if ((*leftover)[i] && (*leftover)[i] == '\n')
		i++;
	line = malloc((size_t)(sizeof(char) * (i + 1)));
	if (!line)
		return (free(*leftover), NULL);
	ft_strlcpy(line, *leftover, i + 1);
	tmp = *leftover;
	*leftover = ft_strdup(tmp + i);
	free(tmp);
	if (!(*leftover))
		return (free(line), NULL);
	if (*leftover[0] == '\0')
	{
		free(*leftover);
		*leftover = NULL;
	}
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*leftover;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!get_line(fd, &leftover))
		return (NULL);
	if (!leftover)
		return (NULL);
	return (build_line(&leftover));
}
