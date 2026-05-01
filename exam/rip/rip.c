#include<stdio.h>

int min_remove(char *str)
{
	int balance = 0;
	int removed = 0;
	while(*str)
	{
		if(*str == '(')
			balance++;
		if(*str == ')')
			balance--;
		if (balance < 0)
		{
			removed++;
			balance = 0;
		}
		str++;
	}
	return (balance + removed);
}

void rip(char *str, int idx, int balance, int remove, int min)
{
	if(!str[idx])
	{
		if(balance==0 && remove == min)
		{
			puts(str);
		}
		return ;
	}
	char c = str[idx];
	if(c == '(' || c == ')')
	{

		str[idx] = ' ';
		rip(str, idx+1, balance, remove+1, min);
		str[idx] = c;
		if(c == '(')
			rip(str, idx+1, balance+1, remove, min);
		else if (balance > 0)
			rip(str, idx+1, balance-1, remove, min);
	}
	else
		rip(str, idx+1, balance, remove, min);
	

}


int main(int ac, char **av)
{
	if ( ac < 2)
		return(1);
	int min = min_remove(av[1]);
	rip(av[1], 0, 0, 0, min);
	return (0);
}