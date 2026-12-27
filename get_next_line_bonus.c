/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamadine <aamadine@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 16:50:36 by aamadine          #+#    #+#             */
/*   Updated: 2026/12/11 23:25:11 by aamadine         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*stash_read(char *stash, int fd)
{
	char	*new;
	char	*buff;
	ssize_t	bytes_readed;

	if (ft_strchr(stash, '\n') != NULL)
		return (stash);
	buff = malloc((size_t)BUFFER_SIZE + 1);
	if (buff == NULL)
		return (ft_free(stash, NULL));
	while (!ft_strchr(stash, '\n'))
	{
		bytes_readed = read(fd, buff, BUFFER_SIZE);
		if (bytes_readed < 0)
			return (ft_free(stash, buff));
		if (bytes_readed == 0)
			break ;
		buff[bytes_readed] = '\0';
		new = ft_strjoin(stash, buff);
		if (new == NULL)
			return (ft_free(stash, buff));
		free (stash);
		stash = new;
	}
	free (buff);
	return (stash);
}

char	*single_line(char *stash)
{
	size_t	counter;
	size_t	len;
	char	*new;

	counter = 0;
	while (stash[counter] && stash[counter] != '\n')
		counter ++;
	if (stash[counter] == '\n')
		counter ++;
	new = malloc(counter + 1);
	if (new == NULL)
		return (NULL);
	len = counter;
	counter = 0;
	while (counter < len)
	{
		new[counter] = stash[counter];
		counter++;
	}
	new[counter] = '\0';
	return (new);
}

char	*update_stash(char *stash, char **line)
{
	char	*new;
	size_t	counter;

	counter = 0;
	while (stash[counter] && stash[counter] != '\n')
		counter ++;
	if (stash[counter] == '\n')
		counter ++;
	if (stash[counter] == '\0')
		return (ft_free(stash, NULL));
	new = ft_strjoin(stash + counter, NULL);
	if (new == NULL)
	{
		free(*line);
		*line = NULL;
	}
	free (stash);
	return (new);
}

char	*get_next_line(int fd)
{
	static char	*stash[SIZE];
	char		*line;

	if (fd < 0 || fd >= FD_MAX || BUFFER_SIZE <= 0 || FD_MAX <= 0 || FD_MAX > 1048576)
        return (NULL);
	stash[fd] = stash_read(stash[fd], fd);
	if (stash[fd] == NULL)
		return (NULL);
	line = single_line(stash[fd]);
	if (line == NULL)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = update_stash(stash[fd], &line);
	return (line);
}
