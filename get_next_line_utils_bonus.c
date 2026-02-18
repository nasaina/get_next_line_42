/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nandrian <nandrian@student.42antananarivo.mg>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/17 11:00:36 by nandrian          #+#    #+#             */
/*   Updated: 2024/04/17 11:01:39 by nandrian         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

/*
** Calculates the length of a string
** @param str: String to measure
** @return: Length of the string, or 0 if str is NULL
*/
size_t	ft_strlen(char *str)
{
	size_t	i;

	i = 0;
	if (str == NULL)
		return (0);
	while (str[i])
		i++;
	return (i);
}

/*
** Concatenates two strings into a newly allocated string
** @param s1: First string (will be freed after joining)
** @param s2: Second string to append
** @return: Newly allocated concatenated string
*/
char	*ft_strjoin(char *s1, char *s2)
{
	size_t	i;
	size_t	j;
	char	*str;

	i = 0;
	j = 0;
	str = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (s1)
	{
		while (s1[i])
		{
			str[i] = s1[i];
			i++;
		}
	}
	while (s2[j])
	{
		str[i] = s2[j];
		i++;
		j++;
	}
	str[i] = '\0';
	free (s1);
	return (str);
}

/*
** Checks if a string contains a newline character
** @param s: String to check
** @return: 1 if newline found, 0 otherwise
*/
int	is_newline(char *s)
{
	size_t	i;

	i = 0;
	if (s == NULL)
		return (0);
	while (s[i] && s[i] != '\n')
		i++;
	if (s[i] == '\n')
		return (1);
	return (0);
}

/*
** Duplicates a string into newly allocated memory
** @param src: Source string to duplicate
** @return: Newly allocated copy of src, or NULL if src is NULL or allocation fails
*/
char	*ft_strdup(char *src)
{
	char	*dest;
	size_t	size;
	size_t	i;

	i = 0;
	if (!src)
	{
		return (NULL);
	}
	size = ft_strlen(src);
	dest = malloc(size + 1);
	if (!dest)
		return (NULL);
	while (src[i])
	{
		dest[i] = src[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}
