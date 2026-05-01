/*
sırala
sonra her eleman sağdakinden büyük mü diye bak
büyük değilse sağındaki elemanlardan kendinden büyük ama en küçük olanla yer değiştir.
yer değişen elamnın sağındakşleri tersine çevir.
*/

int	ft_strlen(char *str)
{
	int i = 0;
	if (!str)
		return (0);
	while (str[i])
		i++;
	return (i);
}

char	*ft_sortchr(char *str)
{
	char	*sorting = malloc(sizeof(char) * ft_strlen(str));
	char	*temp;
	int i;
	int len = ft_strlen(str);
	while (*str)
	{
		i = 0;
		while (str[i])
		{
			if(temp > str[i])
				temp = str[i];
			i++;
		}
		str++;
	}
}
#include <stdio.h>

int main()
{
	
}