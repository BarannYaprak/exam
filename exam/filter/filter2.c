#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 5
#endif


int	ft_strchr(char *av)
{
	while(*av)
	{
		if(*av == '\n')
			return (1);
		av++;
	}
	return (0);
}

void filter(char *line, char* av)
{
	int i;

	while(*line)
	{
		i = 0;
		while (line[i] == av[i] && line[i])
		{
			i++;
		}
		if (!av[i])
		{
			while(i--)
			{
				write(1, "*",1);
				line++;
			}
		}//bba
		else
		{
			write(1, line, 1);
			line++;
		}
	}
}
char	*ft_connect(char *line, char *buff)
{
	int i = 0;
	char *join = calloc((strlen(line) + strlen(buff) + 1), sizeof(char));
	if (!join)
	{
		perror("Error");
		return (NULL);
	}
	while(line[i])
	{
		join[i] = line[i];
		i++;
	}
	while(*buff)
	{
		join[i] = *buff;
		buff++;
		i++;
	}
	join[i] = '\0';
	free(line);
	return (join);
}


int main (int ac, char **av)
{
	if ( ac != 2)
		return(1);
	ssize_t	size = 1;
	char *buff = calloc(sizeof(char), (BUFFER_SIZE + 1));
	if (!buff)
	{
		perror("Error");
		return (1);
	}
	char *line = calloc(sizeof(char), 1);
	if (!line)
	{
		free(buff);
		perror("Error");
		return (1);
	}
	while(size)
	{
		size = read(0, buff, BUFFER_SIZE);
		if (size == -1)
		{
			free(buff);
			free(line);
			perror("Error");
			return (1);
		}
		buff[size] = '\0';
		line = ft_connect(line, buff);
		if (size < BUFFER_SIZE && !ft_strchr(buff))
		{
			filter(line, av[1]);
			break;
		}
		//printf("line:%s\n", line);
		if (!line)
		{
			free(line);
			free(buff);
			return (1);
		}
	}
	free(line);
	free(buff);
	write(1, "\n", 1);
	return (0);
}