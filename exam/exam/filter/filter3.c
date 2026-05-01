#include<stdlib.h>
#include<fcntl.h>
#include<string.h>
#include<stdio.h>
#include<unistd.h>
#ifndef BUFFER_SIZE
#define BUFFER_SIZE 5
#endif



char	*ft_connect(char *line, char *buff)
{
	char *str = calloc(sizeof(char), strlen(line) + strlen(buff) + 1);
	if (!str)
	{
		perror("Error");
		return (NULL);
	}
	int i = 0;
	while(line[i])
	{
		str[i] = line[i];
		i++;
	}
	while(*buff)
	{
		str[i] = *buff;
		i++;
		buff++;
	}
	str[i] = '\0';
	free(line);
	return (str);
}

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
void filter(char *line, char *filt)
{
	size_t i = 0;
	size_t j = 0;
	while(*line)
	{
		i = 0;
		while(filt[i] == line[i] && line[i])
		{
			i++;
		}
		if(!filt[i])
		{
			j = 0;
			while(j < strlen(filt))
			{
				write(1, "*", 1);
				j++;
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
	if (ac !=2)
	{
		return (1);
	}
	int size = 1;
	char *buff = calloc(sizeof(char), BUFFER_SIZE + 1);
	if (!buff)
	{
		perror("Error");
		return (1);
	}
	char *line = calloc(sizeof(char), 1);
	if (!line)
	{
		perror("Error");
		free(buff);
		return (1);
	}
	while(size)
	{
		size = read(0, buff, BUFFER_SIZE);
		if(size == -1)
		{
			perror("Error");
			free(line);
			free(buff);
			return (1);
		}
		buff[size] = '\0';
		line = ft_connect(line, buff);
		if (!line)
		{
			free(line);
			free(buff);
			return (1);
		}
		if (size < BUFFER_SIZE && !ft_strchr(buff))
		{
			filter(line, av[1]);
			free(line);
			free(buff);
			break ;
		}
	}
	// filter(line, av[1]);
	// free(line);
	// free(buff);
	return (0);
}

// ( printf 'abc'; sleep 2; printf 'defghijklmnop' ) | ./filter3 a | od -An -c