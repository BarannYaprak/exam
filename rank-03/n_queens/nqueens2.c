#include<stdlib.h>
#include<stdio.h>
void print_col(int arr[], int col)
{
	int i = 0;

	while(i < col)
	{
		fprintf(stdout, "%d", arr[i]);
		if(i < col-1)
			fprintf(stdout, " ");
		i++;
	}
	fprintf(stdout, "\n");
}

int is_safe(int arr[], int col, int row)
{
	int i = 0;

	while(i < col)
	{
		if(arr[i] == row)
			return(0);
		if(arr[i] - row == i - col)
			return(0);
		if(arr[i] - row == -(i - col))
			return(0);
		i++;
	}
	return(1);
}
void my_queen(int arr[], int size, int col)
{
	int row = 0;

	if (col == size)
	{
		print_col(arr, col);
		return ;
	}
	while(row < size)
	{
		if(is_safe(arr, col, row))
		{
			arr[col] = row;
			my_queen(arr, size, col+1);
		}
		row++;
	}
}

int main(int ac, char **av)
{
	if (ac != 2)
		return(1);

	int size = atoi(av[1]);
	int arr[20];
	if (size < 4 && size !=1)
	{
		fprintf(stdout, "\n");
		return(0);
	}
	my_queen(arr, size, 0);
}