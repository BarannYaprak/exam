/*
// hedef abc -> cba
// abc şeklinde sırala
// her karakter sağındakinden büyük mü diye kontrol et.
// sağındakinden büyük olmayan karak teri sağındakilerden kendinden büyük ama en küçün olan ile swap et.
// swap edilen indeksin sağını ters şekilde sırala. 
// permutationu yazdır.
// cba elde ebne kadar devam et

///////////////// lazım olan fonksiyonlar ///////////////////////
// alfabetik sıralayan fonksiyon
// her katakter sağındakinden büyük mü bakan fonksiyon
// sağındakinden büyük ama en küçük ile swap eden fonksiyon
// reverse eden fonksiyon.
*/
#include<stdio.h>

void sort(char *str)
{
	int i;
	char big;
	int j = 0;
	while(str[j])
	{
		i = 0;
		while(str[i+1])
		{
			if(str[i] > str[i+1])
			{
				big = str[i];
				str[i] = str[i+1];
				str[i+1] = big;
			}
			i++;
		}
		j++;
	}
}
int ft_strlen(char *str)
{
	int size = 0;
	if(!str)
		return (0);
	while(*str)
	{
		size++;
		str++;
	}
	return(size);
}
void swap(char *av)
{
	int i = 0;
	char *tmp;
	char *swap = av;
	char c;
	while(av[i])
	{
		if(*swap < av[i])
		{
			tmp = av + i;
			break;
		}
		i++;
	}
	while(av[i])
	{
		if(*swap < av[i] && *tmp > av[i])
			tmp = av + i;
		i++;
	}
	c = *tmp;
	*tmp = *swap;
	*swap = c;
}
void reverse(char *av)
{
	int i = 0;
	av++;
	int j = ft_strlen(av) - 1;
	char swp;
	while(i < ft_strlen(av) / 2)
	{
		swp = av[i];
		av[i] = av[j];
		av[j] = swp;
		i++;
		j--;
	}
}
char *is_check(char *str)
{
	int i = ft_strlen(str);
	while(i > 0)
	{
		if (str[i-1] < str[i])
			return (str + (i-1));
		i--;
	}
	return NULL;
}
int main(int ac, char **av)
{
	char *tmp= NULL;
	if (ac != 2)
		return(1);
	sort(av[1]);
	puts(av[1]);
	while(is_check(av[1]))
	{
		tmp = is_check(av[1]);
		swap(tmp);
		reverse(tmp);
		puts(av[1]);
	}
	return(0);
}
