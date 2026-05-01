/*
-bac yazdı
-abc sıralıyacağım
abc'yi yazdır
-cba ulaşmaya çalışıcam
-abc yi yazdım sondan başlayıp her karakter sağındakinden büyük mü diye bakacağım
-eğer sağdakinden küçük bir karakter bulursam. 
Sağındaki karakterlerden kendinden büyük ama en küşük olanıyla swap et
abc -> acb
-swap edilen indeksteki karakterin sağındaki karakterleri tersten sıralayacağım
facb f'yi swap ettik diyelim facb -> fbca
- permutationu yazdır
-cba'yı elde edene kadar yani tüm karakterler sağındakinden büyük olana kadar 
bu iterasyonlar devam edecek.

----hangi fonksiyonlar lazım
alfabetik sıralayan bir fonksiyon.
tüm karakterler sağındakinden büyük mü diye bakan bir fonksiyon lazım.
swap eden bir fonksiyon lazım.
swaptan sonrasını tersten sıraalayıan bir fonksiyon lazım.
hepsini çalıştıran bir döngü lazım.

*/
#include<stdlib.h>

int ft_strlen(char *str)
{
	int i = 0;
	while(*str)
	{
		str++;
		i++;
	}
	return (i);
}
void sorting(char *s)
{
	int	i = 0;
	int j;
	char tmp;

	while(s[i])
	{
		j = 0;
		while(s[j+1])
		{
			if (s[j] > s[j+1])
			{
				tmp = s[j];
				s[j] = s[j + 1];
				s[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

char *is_check(char *s)
{
	int i = ft_strlen(s) - 1;
	while (i > 0)
	{
		if (s[i-1] < s[i])
		{
			return (s + (i-1));
		}
		i--;
	}
	return (NULL);
}
void swap(char *swap)
{
	int	i = 0;                                                 
	char *source = swap;
	char *dest;
	while(swap[i])
	{
		if(*source < swap[i])
		{
			dest = swap + i;
			break;
		}
		i++;
	}
	while(swap[i])
	{
		if (*source < swap[i])
		{
			if (*dest > swap[i])
				dest = swap + i;
		}
		i++;
	}                                                                 //c b d a g
	char sou = *source;                                              // d b c a g
	*source = *dest;
	*dest = sou;
}

void reverse(char *swap)
{
	swap++;
	int i = ft_strlen(swap) - 1;
	int j = 0;
	char c;

	while (j < (ft_strlen(swap) / 2))
	{
		c = swap[i];
		swap[i] = swap[j];
		swap[j] = c;
		j++;
		i--;
	}
}
#include<stdio.h>
int main(int ac, char **av)
{
	char *swp;
	if (ac != 2)
		return (1);
	
	sorting(av[1]);
	puts(av[1]);
	while (is_check(av[1]))
	{
		swp = is_check(av[1]);
		swap(swp);
		reverse(swp);
		puts(av[1]);
	}
	return (0);
}
