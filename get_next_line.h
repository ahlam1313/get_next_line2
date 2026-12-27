/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamadine <aamadine@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 15:26:00 by aamadine          #+#    #+#             */
/*   Updated: 2026/12/08 23:21:46 by aamadine         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE 
#  define BUFFER_SIZE 42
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
