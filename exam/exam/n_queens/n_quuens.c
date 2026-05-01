#include <stdlib.h>
#include <stdio.h>

void print_queen(int *queens, int n)
{
	int i = 0;
	while(i < n)
	{
		fprintf(stdout, "%d", queens[i]);
		if (i < n-1)
			fprintf(stdout, " ");
		i++;
	}
	fprintf(stdout, "\n");
}
int is_valid(int *queens, int col, int row)
{
	int i = 0;

	while (i < col)
	{
		if (queens[i] == row)
			return(0);
		if (queens[i] - row == i - col)
			return (0);
		if (queens[i] - row == -(i - col))
			return (0);
		i++;
	}
	return(1);
}

void my_queens (int *queens, int n, int col)
{
	int row = 0;

	if (col == n)
	{
		print_queen(queens, n);
		return ;
	}

	while (row < n)
	{
		if(is_valid(queens, col, row))
		{
			queens[col] = row;
			my_queens(queens, n, col+1); 
		}
		row++;
	}
}

int	main(int ac, char **av)
{
	if(ac != 2)
	{
		return(0);
	}
	int n = atoi(av[1]);
	if (n == 0)
		return(0);
	// else if (n < 4)
	// 	return(0);
	int queens[1000];
	my_queens(queens, n, 0);
	return(0);
}