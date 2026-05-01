#include<unistd.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 5
#endif

int ft_strchr(char *s)
{
	while(*s)
	{
		if(*s == '\n')
			return (1);
		s++;
	}
	return (0);
}

char	*ft_connect(char *dest, char *source)
{
	char *tmp = calloc(sizeof(char), strlen(dest) + strlen(source) + 1);
	if (!tmp)
	{
		perror("Error");
		return(0);
	}
	int i = 0;
	while(dest[i])
	{
		tmp[i] = dest[i];
		i++;
	}
	while(*source)
	{
		tmp[i] = *source;
		i++;
		source++;
	}
	tmp[i] = '\0';
	free(dest);
	return(tmp);
}


void	filter(char *line, char *av)
{
	int i = 0;
	while(*line)
	{
		while(line[i] == av[i] && line[i])
			i++;
		if(!av[i])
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
	if (ac != 2)
		return(1);
	char *buf = calloc(sizeof(char), BUFFER_SIZE + 1);
	if(!buf)
	{
		perror("Error");
		return(1);
	}
	char *line = calloc(sizeof(char), 1);
	if (!line)
	{
		free(buf);
		perror("Error");
		return(1);
	}
	int size = 1;
	while(size)
	{
		size = read(0, buf, BUFFER_SIZE);
		if(size == -1)
		{
			free(buf);
			free(line);
			return(1);
		}
		buf[size] = 0;
		line = ft_connect(line, buf);
		if(!line)
		{
			free(buf);
			free(line);
			return (1);
		}
		if (size < BUFFER_SIZE && !ft_strchr(buf))
		{
			filter(line, av[1]);
			free(buf);
			free(line);
			break ;
		}
	}
	return (0);
}