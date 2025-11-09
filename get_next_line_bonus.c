/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoel-hao <yoel-hao@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 17:43:55 by yoel-hao          #+#    #+#             */
/*   Updated: 2025/11/09 12:48:59 by yoel-hao         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*stock_in_arr(char *arr)
{
	int		i;
	char	*stock;

	if (!arr)
		return (NULL);
	i = 0;
	while (arr[i] && arr[i] != '\n')
		i++;
	if (!arr[i])
		return (free(arr), NULL);
	i++;
	stock = ft_strdup(arr + i);
	free(arr);
	return (stock);
}

static char	*ft_get_line(char *arr)
{
	int		i;
	int		j;
	char	*line;

	if (!arr || !arr[0])
		return (arr = NULL, NULL);
	i = 0;
	while (arr[i] && arr[i] != '\n')
		i++;
	if (arr[i] == '\n')
		i++;
	line = malloc(sizeof(char) * (i + 1));
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = arr[j];
		j++;
	}
	line[i] = '\0';
	return (line);
}

static char	*read_buffer(char *arr, int fd)
{
	char	*tmp;
	char	*buffer;
	int		size;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	while (!ft_strchr(arr, '\n'))
	{
		size = read(fd, buffer, BUFFER_SIZE);
		if (size == 0)
			break ;
		if (size < 0)
			return (free(buffer), NULL);
		buffer[size] = '\0';
		tmp = ft_strjoin(arr, buffer);
		free(arr);
		arr = tmp;
	}
	free(buffer);
	return (arr);
}

char	*get_next_line(int fd)
{
	static char	*arr[1024];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	arr[fd] = read_buffer(arr[fd], fd);
	if (!arr[fd])
		return (NULL);
	line = ft_get_line(arr[fd]);
	arr[fd] = stock_in_arr(arr[fd]);
	return (line);
}
