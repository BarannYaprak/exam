#include<unistd.h>
#include<stdlib.h>
#include<stdio.h>
#ifndef BUFFER_SIZE
#define BUFFER_SIZE 10
#endif
#include<string.h>

void filter(char *line, char *av)
{
	int i;
	while (*line)
	{
		i = 0;
		while(line[i] == av[i] && av[i])
		{
			i++;
		}
		if(!av[i])
		{
			while(i > 0)
			{
				write(1, "*", 1);
				line++;
				i--;
			}
		}
		else
		{
			write(1, line, 1);
			line++;
		}
	}
}

char *ft_connect(char *line, char *buff)
{
	char *connect = calloc(sizeof(char), strlen(line) + strlen(buff) + 1);
	if(!connect)
	{
		return (NULL);
	}
	int i = 0;
	while(line[i])
	{
		connect[i] = line[i];
		i++;
	}
	while(*buff)
	{
		connect[i] = *buff;
		buff++;
		i++;
	}
	connect[i] = '\0';
	free(line);
	return (connect);
}

int main(int ac, char **av)
{
	if (ac != 2 || !av[1][0])
	{
		return (1);
	}
	int size = 1;
	char *buff = calloc(sizeof(char), BUFFER_SIZE + 1);
	if (!buff)
	{
		perror("Error: ");
		return (1);
	}
	char *line = calloc(sizeof(char), 1);
	if (!line)
	{
		free(buff);
		perror("Error: ");
		return (1);
	}
	while(size)
	{
		size = read(0, buff, BUFFER_SIZE);
		if(size == -1)
		{
			perror("Error: ");
			free(buff);
			free(line);
			return (1);
		}
		buff[size] = 0;
		line = ft_connect(line, buff);
		if(!line)
		{
			perror("Error: ");
			free(buff);
			free(line);
			return (1);
		}
	}
	filter(line, av[1]);
	free(buff);
	free(line);
	return (0);
}