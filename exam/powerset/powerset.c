#include <stdlib.h>
#include <stdio.h>
void ft_puts(int subset[], int sub_size)
{
	int i = 0;
	while (i < sub_size)
	{
		printf("%d", subset[i]);
		if(i != sub_size-1)
			printf(" ");
		i++;
	}
	printf("\n");
}

void	powerset(int arry[], int subset[], int idx, int sub_size, int target_sum, int ar_size)
{
	int i = 0;
	int sum = 0;
	if (idx == ar_size)
	{
		while (i < sub_size)
		{
			sum +=subset[i];
			i++;
		}
		if (sum == target_sum)
		{
			ft_puts(subset, sub_size);
		}
		return ;
	}
	subset[sub_size] = arry[idx];
	sub_size++;
	powerset(arry, subset, idx + 1, sub_size, target_sum, ar_size);
	sub_size--;
	powerset(arry, subset, idx + 1, sub_size, target_sum, ar_size);
}

int	main (int ac, char **av)
{
	if(ac < 2)
		return(0);
	int arry[ac -2];
	int subset[100];
	int i = 0;
	av++;
	int sum = atoi(*av);
	av++;
	while(i < ac-2)
	{
		arry[i] = atoi(*av);
		i++;
		av++;
	}
	powerset(arry, subset, 0, 0, sum, ac-2);
	return(0);
}