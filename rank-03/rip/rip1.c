

int r_min(char *s)
{
	int i = 0;
	int balance = 0;
	int remove = 0;
	while(s[i])
	{
		if(s[i] == '(')
			balance++;
		if(s[i] == ')')
			balance--;
		if(balance < 0)
		{
			remove++;
			balance = 0;
		}
		i++;
	}
	return (balance + remove);
}

void rip(char *av, int balance, int removed, int min, int i)
{
	if(!av[i])
	{
		if(balance == 0 && removed == min)
			puts(av);
		return ;
	}
	char c = av[i];
	if(av[i] == '(' || av[i] == ')')
	{
		av[i] = ' ';
		rip(av, balance, removed + 1, min, i + 1);
		av[i] = c;
		if(av[i] == '(')
			rip(av, balance + 1, removed, min, i + 1);
		if(balance > 0)
			rip(av, balance - 1, removed, min, i + 1);
	}
}

int main(int ac, char **av)
{
	if (ac != 2)
	{
		return(1);
	}
	int min = r_min(av[1]);
	rip(av[1], 0, 0, min, 0);
	return(0);
}