/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamadine <aamadine@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 15:25:31 by aamadine          #+#    #+#             */
/*   Updated: 2026/12/11 23:29:15 by aamadine         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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

char	*update_stash(char *stash)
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
	free (stash);
	return (new);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (BUFFER_SIZE <= 0 || fd < 0)
	{
		stash = ft_free(stash, NULL);
		return (NULL);
	}
	stash = stash_read(stash, fd);
	if (stash == NULL)
		return (NULL);
	line = single_line(stash);
	if (line == NULL)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = update_stash(stash);
	return (line);
}


#include <fcntl.h>
int main ()
{
	char * x = get_next_line(open("zahra.txt", O_RDONLY));
	printf("%s\n", x);	
}