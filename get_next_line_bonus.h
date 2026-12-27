/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamadine <aamadine@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 16:50:49 by aamadine          #+#    #+#             */
/*   Updated: 2026/12/08 23:23:35 by aamadine         ###   ########.fr       */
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

# ifndef FD_MAX
#  define FD_MAX 1048576
# endif

# undef SIZE

# if FD_MAX <= 0 || FD_MAX > 1048576
#  define SIZE 1
# else
#  define SIZE FD_MAX
# endif

size_t	ft_strlen(char *x);
char	*ft_strchr(char *x, int c);
char	*ft_strjoin(char *s1, char *s2);
char	*ft_free(char *s1, char *s2);
char	*stash_read(char *stash, int fd);
char	*single_line(char *stash);
char	*update_stash(char *stash, char **line);
char	*get_next_line(int fd);

#endif
