
void powerset(int arry[], int sum, int sub_size, int idx, int set_size, int subset[])
{
	int i = 0;
	int set_sum =  0;
	if(idx == set_size)
	{
		while(i < sub_size)
		{
			sum += subset[i];
			i++;
		}
		if(set_sum == sum)
		{
			print_sub(arry, sub_size);
		}
		return ;
	}
	subset[sub_size] = arry[idx];
	sub_size++;
	powerset(arry, sum, sub_size, idx+1, set_size, subset);
	sub_size--;
	powerset(arry, sum, sub_size, idx+1, set_size, subset);
}



int main(int ac, char **av)
{
	if (ac < 2)
		return(1);
	av++;
	int arry[ac];
	int sum = atoi(*av);
	int sub_size = 0;
	av++;
	int i = 0;
	int subset[100];
	while(i < ac-2)
	{
		arry[i] = atoi(av[i]);
		i++;
	}
	powerset(arry, sum, sub_size, 0, ac-2, subset);
}