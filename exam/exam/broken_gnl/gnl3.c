#include "broken_gnl.h"
#include <stdio.h>
char *ft_strchr(char *s, int c)
{
    int i = 0;
	if(!s)
		return (NULL);
    while (s[i] != c && s[i])
        i++;
    if (s[i] == c)
        return (s + i);
    else
        return (NULL);
}
void *ft_memcpy(void *dest, const void *src, size_t n)
{
	if (!dest || !src)
		return (dest);
    while (n > 0)
	{
        ((char *)dest)[n - 1] = ((char *)src)[n - 1];
		n--;
	}
    return (dest);
}
size_t ft_strlen(char *s)
{
    size_t ret = 0;
	if(!s)
		return(0);
    while (*s)
    {
        s++;
        ret++;
    }
    return (ret);
}
int str_append_mem(char **s1, char *s2, size_t size2)
{
    size_t size1 = ft_strlen(*s1);
    char *tmp = malloc(size2 + size1 +1);
    if (!tmp)
        return 0;
    ft_memcpy(tmp, *s1, size1);
    ft_memcpy(tmp + size1, s2, size2);
    tmp[size1 + size2] = 0;
    free(*s1);
    *s1 = tmp;
    return 1;
}
int str_append_str(char **s1, char *s2)
{
    return str_append_mem(s1, s2, ft_strlen(s2));
}
void *ft_memmove(void *dest, const void *src, size_t n)
{
    if (dest > src)
        return (ft_memcpy(dest, src, n));
    else if (dest == src)
        return (dest);
    size_t i = 0;
    while (i <= n)
    {
        ((char *)dest)[i] = ((char *)src)[i];
		i++;
    }
    return (dest);
}
char *get_next_line(int fd)
{
    static char b[BUFFER_SIZE + 1] = "";
    char *ret = NULL;
    char *tmp = NULL;
	char *line = NULL;
	int read_ret;

	if (b[0])
	{
		if (ft_strchr(b, '\n'))
		{
			tmp = ft_strchr(b, '\n');
			if (!str_append_mem(&line, b, tmp - b + 1))
			{
				perror("Error");
				return (NULL);
			}
			return (line);
		}
		else
		{
			if (!str_append_str(&ret, b))
			{
				perror("Error");
				return (NULL);
			}
		}
	}
    while (!tmp)
    {
		read_ret = read(fd, b, BUFFER_SIZE);
		if (read_ret == -1)
		{
			perror("Error");
			free(ret);
            return NULL;
		}
		b[read_ret] = 0;
		if (read_ret == 0)
		{
			break;
		}
        if (!str_append_str(&ret, b))
		{
			perror("Error");
			free(ret);
            return (NULL);
		}
		tmp = ft_strchr(b, '\n');
    }
	if (!read_ret)
	{
		return (ret);
	}
	ft_memmove(b, tmp + 1, ft_strlen(tmp + 1) + 1);
	tmp = ft_strchr(ret, '\n');
	//printf("ret:%s\n", ret);
    if (!str_append_mem(&line, ret, tmp - ret  + 1))
    {
        free(ret);
        return (NULL);
    }
	free(ret);
    return (line);
}
#include<fcntl.h>
int main()
{
	int fd = open("infile.txt", O_RDWR, 0777);
	char *s = get_next_line(0);
	write(fd, s, ft_strlen(s));
	free(s);
	// s = get_next_line(fd);
	// printf("main:%s", s);
	// free(s);
}