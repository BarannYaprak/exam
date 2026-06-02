#include<stdlib.h>
#include<stdio.h>
void print_set(int queen[], int size)
{
	int i = 0;

	while(i < size)
	{
		printf("%d", queen[i]);
		if(i < size - 1)
			printf(" ");
		i++;
	}
	printf("\n");
}

int is_valid(int arr[], int col, int row)
{
	int i = 0;
	while(i < col)
	{
		if (arr[i] == row)
			return(0);
		if (arr[i] - row == i - col)
			return(0);
		if (arr[i] - row == -(i - col))
			return(0);
		i++;
	}
	return (1);
}

void my_queen(int arr[], int size, int col)
{
	if (col == size)
	{
		print_set(arr, size);
	}
	int row = 0;
	while(row < size)
	{
		if (is_valid(arr, col, row))
		{
			arr[col] = row;
			my_queen(arr, size, col + 1);
		}
		row++;
	}
}



int main(int ac, char **av)
{
	if (ac != 2)
		return(1);
	int arr[20];
	int size = atoi(av[1]);
	if(size == 1)
		printf("%d\n", 0);
	else if(size < 4)
		printf("\n");
	my_queen(arr, size, 0);
	return (0);
}