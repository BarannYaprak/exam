#include "broken_gnl.h"
#include <fcntl.h>
#include <stdio.h>

char *ft_strchr(char *s, int c)
{
    int i = 0;
	if (!s)
		return NULL;
    while (s[i] != c && s[i])
        i++;
    if (s[i] == c)
        return s + i;
    else
        return NULL;
}
void *ft_memcpy(void *dest, const void *src, size_t n)
{
    while (n > 0)
	{
        ((char *)dest)[n - 1] = ((char *)src)[n - 1];
		n--;
	}
    return dest;
}
size_t ft_strlen(char *s)
{
    size_t ret = 0;
	if (!s)
		return (0);
    while (*s)
    {
        s++;
        ret++;
    }
    return (ret);
}
int str_append_mem(char **s1, char *s2, size_t size2)
{
	if (!s2)
	{
		return (1);
	}
    size_t size1 = ft_strlen(*s1);
    char *tmp = malloc(size2 + size1 + 1);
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
    size_t i = 0;
    if (dest <= src)
    {
        while (i < n)
        {
            ((char *)dest)[i] = ((char *)src)[i];
            i++;
        }
    }
    else
    {
        i = n;
        while (i > 0)
        {
            ((char *)dest)[i - 1] = ((char *)src)[i - 1];
            i--;
        }
    }
    return dest;
}
char *get_next_line(int fd)
{
    static char b[BUFFER_SIZE + 1] = "";
    char *ret = NULL;
	int read_ret = 1;
    char *tmp = NULL;

	if (b[0])
	{
		tmp = ft_strchr(b, '\n');
		if (tmp)
		{
			if (!str_append_mem(&ret, b, (size_t)(tmp - b) + 1))
				return (NULL);
			ft_memmove(b, tmp + 1, ft_strlen(tmp + 1) + 1);
			return (ret);
		}
		if (!str_append_str(&ret, b))
			return (NULL);
		b[0] = 0;
	}
	while (1)
	{
		read_ret = read(fd, b, BUFFER_SIZE);
		if (read_ret == -1)
		{
			free(ret);
			return (NULL);
		}
		if (read_ret == 0)
			break;
		b[read_ret] = 0;
		tmp = ft_strchr(b, '\n');
		if (tmp)
		{
			if (!str_append_mem(&ret, b, (size_t)(tmp - b) + 1))
			{
				free(ret);
				return (NULL);
			}
			ft_memmove(b, tmp + 1, ft_strlen(tmp + 1) + 1);
			return (ret);
		}
		if (!str_append_str(&ret, b))
		{
			free(ret);
			return (NULL);
		}
		b[0] = 0;
	}
	if (!ret || !ret[0])
	{
		free(ret);
		return (NULL);
	}
	return (ret);
}

int main()
{
	int fd = open("include.txt", O_CREAT | O_RDWR, 0777);
	//printf("fd:%d\n", fd);
	while(1)
	{
		char *s = get_next_line(fd);
		if (!s)
			break;
		//write(fd, s, ft_strlen(s));
		//printf("------------\n");
		printf("main:%s\n", s);
		free(s);
	}
	// s = get_next_line(fd);
	// free(s);
}
