/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nandrian <nandrian@student.42antananarivo.mg>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/17 11:01:19 by nandrian          #+#    #+#             */
/*   Updated: 2024/04/17 11:05:15 by nandrian         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

/*
** Extracts the remaining text after the first newline character
** @param str: String containing a newline (will be freed)
** @return: Newly allocated string with text after newline, or NULL if str is NULL
*/
char	*get_last(char *str)
{
	char	*last;
	int		i;
	int		j;
	int		len;

	i = 0;
	if (!str)
		return (NULL);
	while (str[i] != '\n' && str[i])
		i++;
	len = ft_strlen(str);
	last = malloc(len - i + 1);
	if (!last)
		return (NULL);
	j = 0;
	while (str[i])
	{
		last[j] = str[i + 1];
		i++;
		j++;
	}
	last[j] = '\0';
	free (str);
	return (last);
}

/*
** Extracts the text up to and including the first newline character
** @param str: String to extract from
** @return: Newly allocated string containing the line, or NULL if str is NULL
*/
char	*get_first(char *str)
{
	char	*first;
	int		i;
	int		j;

	i = 0;
	if (!str)
		return (NULL);
	while (str[i] != '\n' && str[i])
		i++;
	first = malloc(i + 2);
	j = 0;
	while (j < i + 1)
	{
		first[j] = str[j];
		j++;
	}
	first[j] = '\0';
	return (first);
}

/*
** Reads from file descriptor until a newline is found or EOF is reached
** @param fd: File descriptor to read from
** @param stash: Previously read content (may be NULL)
** @return: Updated stash with newly read content, or NULL on read error
*/
char	*ft_read(int fd, char *stash)
{
	int		nread;
	char	*buffer;

	nread = 1;
	buffer = malloc(BUFFER_SIZE + 1);
	while (nread > 0 && !is_newline(stash))
	{
		nread = read(fd, buffer, BUFFER_SIZE);
		if (nread > 0)
		{
			buffer[nread] = '\0';
			stash = ft_strjoin(stash, buffer);
		}
	}
	if (nread == -1)
		return (free(buffer), NULL);
	free (buffer);
	return (stash);
}

/*
** Reads and returns one line at a time from a file descriptor
** Supports multiple file descriptors simultaneously
** @param fd: File descriptor to read from
** @return: The next line including newline character, or NULL if EOF or error
*/
char	*get_next_line(int fd)
{
	static char	*last[1024];
	char		*first;

	if (!is_newline(last[fd]))
		last[fd] = ft_read(fd, last[fd]);
	first = get_first(last[fd]);
	if (first == NULL)
		return (NULL);
	last[fd] = get_last(last[fd]);
	if (last[fd][0] == '\0' )
	{
		free (last[fd]);
		last[fd] = NULL;
	}
	return (first);
}
