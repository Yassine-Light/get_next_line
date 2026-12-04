/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ylaghrib <ylaghrib@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:51:54 by ylaghrib          #+#    #+#             */
/*   Updated: 2026/12/01 11:45:41 by ylaghrib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# if BUFFER_SIZE < 0 || BUFFER_SIZE >= PTRDIFF_MAX
#  undef BUFFER_SIZE
#  define BUFFER_SIZE 0
# endif

# ifndef FD_LIMIT
#  define FD_LIMIT 1048576
# endif

# if FD_LIMIT < 0
#  undef FD_LIMIT
#  define FD_LIMIT 0
# endif

char	*get_next_line(int fd);
size_t	ft_strlen(const char *s);
int		ft_chr_line(const char *str);
size_t	ft_strlcpy(char *dst, const char *src, size_t size);
char	*ft_strdup(char *str);
char	*ft_strjoin(char const *s1, char const *s2);

#endif
