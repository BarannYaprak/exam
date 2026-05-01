#include<unistd.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 5
#endif

int is_check(char *line, char *word)
{
	int i = 0;
	while (line[i] == word[i] && word[i])
	{
		i++;
	}
	if (!word[i])
		return (1);
	return (0);
}
void filter(char *line, char *word)
{
	size_t len;
	while (*line)
	{
		len = strlen(word);
		if (is_check(line, word))
		{
			while (len--)
			{
				write(1, "*", 1);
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

int ft_strchar(char *s)
{
	while(*s)
	{
		if (*s == '\n')
			return (1);
		s++;
	}
	return (0);
}

char *ft_connect(char *buff, char *line)
{
	size_t s_line = strlen(line);
	size_t s_buff = strlen(buff);
	char *str = malloc(sizeof(char) * (s_line + s_buff + 1));
	if (!str)
	{
		free(buff);
		free(line);
		return (NULL);
	}
	int i = 0;
	int j = 0;
	while (line[i])
	{
		str[i] = line[i];
		i++;
	}
	//printf("i:%d\n", i);
	while (buff[j])
	{
		str[i] = buff[j];
		j++;
		i++;
	}
	str[i] = '\0';
	free(line);
	return (str);
}

int main(int ac, char **av)
{
	int size = 1;
	if (ac != 2)
		return(1);
	char *buff= malloc(sizeof(char) * (BUFFER_SIZE + 1));
	char *line = calloc (1, sizeof(char));
	if (!buff)
	{
		perror("Error");
		free(line);
		return (1);
	}
	if (!line)
	{
		perror("Error");
		free(buff);
		return (1);
	}
	av++;
	while (size)
	{

		size = read(0, buff, BUFFER_SIZE);
		if(size == -1)
		{
			perror("Error");
			free(buff);
			free(line);
			return (1);
		}
		buff[size] = '\0';
		line = ft_connect(buff, line);
		if(!line)
			return (1);
		// if (ft_strchar(buff))
		// {
		// 	filter(line, *av);
		// 	free(line);
		// 	line = calloc (1, sizeof(char));
		// }
		else if (size < BUFFER_SIZE && !ft_strchar(buff))
		{
			filter(line, *av);
			free(line);
			break;
		}
		//printf("Size: %d\n", size);
	}
	free(buff);
	return (0);
}
