/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jocorrea <jocorrea@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/02/12 15:19:41 by jocorrea          #+#    #+#             */
/*   Updated: 2023/02/12 16:28:32 by jocorrea         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*fill_line_buffer(int fd, char *buffer)
{
	ssize_t	r;
	char	*tmp;

	if (BUFFER_SIZE <= 0)
		return (true_free(&buffer));
	tmp = malloc((size_t)BUFFER_SIZE + 1);
	if (!tmp)
		return (true_free(&buffer));
	r = 1;
	while (r > 0 && !ft_strchr(buffer, '\n'))
	{
		r = read(fd, tmp, BUFFER_SIZE);
		if (r > 0)
		{
			tmp[r] = '\0';
			buffer = ft_strjoin(buffer, tmp, r);
			if (!buffer)
				break ;
		}
	}
	free(tmp);
	if (r == -1)
		return (true_free(&buffer));
	return (buffer);
}

char	*split_first_line(char *buffer)
{
	int		i;
	int		j;
	char	*tmp;

	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (buffer[i] == '\n')
		tmp = ft_calloc((i + 2), sizeof(char));
	else
		tmp = ft_calloc((i + 1), sizeof(char));
	if (!tmp)
		return (NULL);
	j = -1;
	while (++j <= i)
		tmp[j] = buffer[j];
	return (tmp);
}

char	*update_line_save(char *buffer)
{
	int		i;
	int		j;
	char	*tmp;

	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (!buffer[i] || !buffer[i + 1])
		return (true_free(&buffer));
	tmp = ft_calloc((ft_strlen(buffer) - i), sizeof(char));
	if (!tmp)
		return (true_free(&buffer));
	j = 0;
	while (buffer[++i])
		tmp[j++] = buffer[i];
	true_free(&buffer);
	return (tmp);
}

char	*get_next_line(int fd)
{
	static char	*buffer = NULL;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (true_free(&buffer));
	if (!buffer || (buffer && !ft_strchr(buffer, '\n')))
		buffer = fill_line_buffer(fd, buffer);
	if (!buffer)
		return (NULL);
	line = split_first_line(buffer);
	if (!line)
		return (true_free(&buffer));
	buffer = update_line_save(buffer);
	return (line);
}
