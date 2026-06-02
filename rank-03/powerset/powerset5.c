#include<stdlib.h>
#include<stdio.h>
void print_sol(int subsets[], int subsize)
{
	int i = 0;
	while(i < subsize)
	{
		printf("%d", subsets[i]);
		if(i < subsize-1)
			printf(" ");
		i++;
	}
	printf("\n");
}

void powerset(int arr[], int subsets[], int sum, int setsize, int subsize, int idx)
{
	int i = 0;
	int total = 0;

	if (idx == setsize)
	{
		while(i < subsize)
		{
			total += subsets[i];
			i++;
		}
		if (total == sum)
		{
			print_sol(subsets, subsize);
		}
		return ;
	}
	subsets[subsize] = arr[idx];
	subsize++;
	powerset(arr, subsets, sum, setsize, subsize, idx + 1);
	subsize--;
	powerset(arr, subsets, sum, setsize, subsize, idx + 1);

}



int main(int ac, char **av)
{
	int i = 0;
	if (ac < 2)
	{
		return (1);
	}
	int arr[ac-2];
	int subsets[100];
	av++;
	int sum = atoi(*av);
	av++;
	while(i < ac-2)
	{
		arr[i] = atoi(*av);
		av++;
		i++;
	}
	powerset(arr, subsets, sum, ac-2, 0, 0);
	return (0);
}