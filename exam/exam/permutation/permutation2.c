/*
// inputu sırala acb -> abc
// permutasyonu yazdır
// sondan başla her karakter sağındakiden büyük mü diye bak
// sağıdakinden büyük olmayan karakteri sağındakilerden kendinden büyük en küçük ile swap et
// swap edilen indekisin sonrasını ters çevir.
// permutasyonu yaz.
// acb 'yi sıraldın abc elde ettin cba elde edene kadar devam et

---------------------
gerekli olan fonksiyonlar.
// alfabetik sıralayan fonksiyon.
// sondan başlayıp her karakter sağındakinden büyük mü diye bakan fonksiyon
// sağındaki büyük en küçük ile swap eden fonksiyon
// ter çeviren fonksiyon
*/
#include<unistd.h>
#include<stdio.h>
void swap(char *swap)
{
	char *tmp = swap;
	char *target;
	int i = 0;
	while(swap[i])
	{
		if(swap[i] > *tmp)
		{
			target = swap + i;
			break;
		}
		i++;
	}
	while(swap[i])
	{
		if(swap[i] > *tmp)
		{
			if(*target > swap[i])
				target = swap + i;
		}
		i++;
	}
	char tc = *target;
	*target = *tmp;
	*tmp = tc;
}

int ft_strlen(char *av)
{
	int i = 0;
	while(av[i])
	{
		i++;
	}
	return (i);
}
char *is_check(char *av)
{
	int i = ft_strlen(av) - 1;

	while (i > 0)
	{
		if(av[i-1] < av[i])
		{
			return (av + (i-1));
		}
		i--;
	}
	return (NULL);
}

void sorting(char *av)
{
	char tmp = *av;
	int	i = 0;
	int j;
	while (av[i])
	{
		j = 0;
		while(av[j + 1])
		{
			if (av[j] > av[j + 1])
			{
				tmp = av[j];
				av[j] = av[j+1];
				av[j+1] = tmp;
			}
			j++;
		}
		i++;
	}
} 

void reverse(char *av)
{
	av++;
	int i = 0;
	int j = ft_strlen(av) - 1;
	char tmp;
	while(i < (ft_strlen(av)/2))
	{
		tmp = av[i];
		av[i] = av[j];
		av[j] = tmp;
		j--;
		i++;
	}
}

int main(int ac, char **av)
{
	char *swp = NULL;
	if (ac != 2)
	{
		return (1);
	}
	sorting(av[1]);
	puts(av[1]);
	while(is_check(av[1]))
	{
		swp = is_check(av[1]);
		swap(swp);
		reverse(swp);
		puts(av[1]);
	}
	return (0);
}