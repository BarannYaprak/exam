#include<unistd.h>
#include<stdlib.h>
#include<stdio.h>

void print_queen(int arr[], int size)
{
	int i = 0;
	while (i < size)
	{
		fprintf(stdout, "%d", arr[i]);
		if(i != (size - 1))
			fprintf(stdout, " ");
		i++;
	}
	fprintf(stdout, "\n");
}
int is_valid(int arr[], int col, int row)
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

void my_queen(int size, int arr[], int col)
{
	if (col == size)
	{
		print_queen(arr, size);
		return ;
	}
	int row = 0;
	while (row < size)
	{
		if(is_valid(arr, col, row))
		{
			arr[col] = row;
			my_queen(size, arr, col + 1);
		}
		row++;
	}
	
}

int main(int ac, char **av)
{
	if(ac ==0)
		return(1);
	int size = atoi(av[1]);
	if (size == 1)
	{
		fprintf(stdout, "0\n");
		return(0);	
	}
	if(size < 4)
	{
		fprintf(stdout, "\n");
		return(0);
	}
	int arr[20];
	my_queen(size, arr, 0);
	return(0);
}