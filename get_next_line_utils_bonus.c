/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamadine <aamadine@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 16:50:56 by aamadine          #+#    #+#             */
/*   Updated: 2026/12/08 23:28:18 by aamadine         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(char *x)
{
	size_t	counter;

	if (x == NULL)
		return (0);
	counter = 0;
	while (x[counter])
	{
		counter ++;
	}
	return (counter);
}

char	*ft_strchr(char *x, char c)
{
	unsigned char		*a;
	unsigned char		b;
	size_t				counter;

	if (x == NULL)
	{
		return (NULL);
	}
	counter = 0;
	a = (unsigned char *)x;
	b = (unsigned char)c;
	while (a[counter])
	{
		if (a[counter] == b)
			return ((char *)&a[counter]);
		counter ++;
	}
	if (b == '\0')
		return ((char *) &a[counter]);
	return (NULL);
}

char	*ft_strjoin(char *s1, char *s2)
{
	size_t	counter;
	size_t	len1;
	char	*new;

	if (s1 == NULL && s2 == NULL)
		return (NULL);
	len1 = ft_strlen(s1);
	new = malloc(len1 + ft_strlen(s2) + 1);
	if (new == NULL)
		return (NULL);
	counter = 0;
	while (s1 != NULL && s1[counter])
	{
		new[counter] = s1[counter];
		counter ++;
	}
	counter = 0;
	while (s2 && s2[counter])
	{
		new[counter + len1] = s2[counter];
		counter ++;
	}
	new[len1 + ft_strlen(s2)] = '\0';
	return (new);
}

char	*ft_free(char *s1, char *s2)
{
	free(s1);
	free(s2);
	return (NULL);
}
