#include<stdio.h>
#include<stdlib.h>

void print_sum(int sub_set[], int sub_size)
{
	int i = 0;

	while(i < sub_size)
	{
		printf("%d", sub_set[i]);
		if (i < sub_size - 1)
			printf(" ");
		i++;
	}
}
void powerset(int subset[], int arr[], int sum, int set_size, int idx, int sub_size)
{
	int i = 0;
	int set_sum = 0;
	if (idx == set_size)
	{
		while(i < sub_size)
		{
			set_sum += subset[i];
			i++;
		}
		if (set_sum == sum)
		{
			print_sum(subset, sub_size);
			printf("\n");
		}
		return ;
	}
	subset[sub_size] = arr[idx];
	sub_size++;
	powerset(subset, arr, sum, set_size, idx+1, sub_size);
	sub_size--;
	powerset(subset, arr, sum, set_size, idx+1, sub_size);
	return ;
}


int main(int ac, char **av)
{
	if (ac < 2)
		return(1);
	int arr[ac - 2];
	int subset[100];
	av++;
	int sum = atoi(*av);
	int i = 0;
	av++;
	while(*av)
	{
		arr[i] = atoi(*av);
		av++;
		i++;
	}
	powerset(subset, arr, sum, ac-2, 0, 0);
	//printf("\n");
	return (0);
}