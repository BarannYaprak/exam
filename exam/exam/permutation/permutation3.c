/*
abc -> cba hedefi
// abc olarak sırala
// yazdır
// sondan başla cba'ya ulaşmak için her karakter sağındakinden büyük mü diye bak
// sağdaki büyük değilse sağındaki kendinden büyük en küçük ile swap et
// swapin sağını ters sırala
// permutasyonu yazdır
// cba elde edene kadar devam et


//////////////
// alfabetik sıralayan fonksiyon
// sondan başlayıp her karakter sağıdakinden büyük mü diye bakan fonksiyon 
// kendinden büyük en küçükle swap eden fonksiyon
// tersten sıralayan fonksiyon
*/
#include<stdio.h>
void sorting(char *av)
{
	int i = 0;
	int j = 0;
	char tmp = *av;
	while(av[i])
	{
		j = 0;
		while(av[j + 1])
		{
			if(av[j] > av[j+1])
			{
				tmp = av[j+1];
				av[j+1] = av[j];
				av[j] = tmp;
			}
			j++;
		}
		i++;
	}
}
int ft_strlen(char *av)
{
	int i = 0;
	if (!av)
		return(0);
	while(av[i])
		i++;
	return (i);
}
void reverse(char *av)
{
	av++;
	int i = 0;
	int j = ft_strlen(av) -1;
	char tmp;
	while(i < (ft_strlen(av) / 2))
	{
		tmp = av[i];
		av[i] = av[j];
		av[j] = tmp;
		i++;
		j--;
	}
}
char *is_check(char *av)
{
	int i = ft_strlen(av) - 1;
	while(i > 0)
	{
		if(av[i-1] < av[i])
			return (av + (i-1));
		i--;
	}
	return (NULL);
}
void swap(char *av)
{
	char *swap = av;
	char *tmp;
	int i = 0;
	while(av[i])
	{
		if (av[i] > *swap)
		{
			tmp = av + i;
			break;
		}
		i++;
	}
	while(av[i])
	{
		if (av[i] > *swap)
		{
			if (av[i] < *tmp)
				tmp = av + i;
		}
		i++;
	}
	char c = *swap;
	*swap = *tmp;
	*tmp = c;
}
int main(int ac, char **av)
{
	if (ac != 2)
		return(1);

	sorting(av[1]);
	puts(av[1]);
	char *tmp = is_check(av[1]);
	while(is_check(av[1]))
	{
		tmp = is_check(av[1]);
		swap(tmp);
		reverse(tmp);
		puts(av[1]);
	}
	return(0);
}