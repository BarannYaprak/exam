#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<string.h>
#ifndef BUFFER_SIZE
#define BUFFER_SIZE 10
#endif
int ft_strlen(char *s)
{
	int i = 0;
	if (!s)
		return(0);
	while(s[i])
	{
		i++;
	}
	return (i);
}
char *ft_connect(char* line, char *buff)
{
	int i = 0;
	char *connect = calloc(sizeof(char), strlen(line) + strlen(buff) + 1);
	if (!connect)
		return (0);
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
	return (connect);
}

void filter(char *line, char *c)
{
	int i;

	while(*line)
	{
		i = 0;
		while(line[i] == c[i] && line[i])
			i++;
		if (!c[i])
		{
			while(i)
			{
				write(1, "*", 1);
				i--;
				line++;
			}
		}
		else
		{
			write(1, line, 1);
			line++;
		}
	}
}

int main(int ac, char **av)
{
	if (ac !=2 || !av[1] || av[1][0] == '\0')
		return(1);
	int size = 1;
	char *buff = calloc(sizeof(char), BUFFER_SIZE+1);
	if (!buff)
	{
		perror("Error");
		return (1);
	}
	char *line = calloc(sizeof(char), 1);
	if(!line)
	{
		perror("Error");
		free(buff);
		return (1);
	}
	while(size)
	{
		size = read(0, buff, BUFFER_SIZE);
		if (size == -1)
		{
			perror("Error:");
			free(buff);
			free(line);
			return(1);
		}
		buff[size] = '\0';
		line = ft_connect(line, buff);
		if(!line)
		{
			perror("Error");
			free(buff);
			free(line);
			return(1);
		}
	}
	filter(line, av[1]);
	free(buff);
	free(line);
	return(0);
}