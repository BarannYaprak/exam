#include<unistd.h>
#include<stdio.h>
#include<stdlib.h>
#include <sys/wait.h>

int	ft_len(char **cmds[])
{
	int i = 0;
	while(cmds[i])
	{
		i++;
	}
	return (i);
}

int		ft_pipe(int size, int (*fd)[2])
{
	int i = 0;

	while(i < size)
	{
		if (pipe(fd[i])== -1)
			return (0);
		i++;
	}
	return (1);
}

int ft_close(int	(*fd)[2])
{
	int	i = 0;

	while()
	close(fd[])
}

int		picoshell(char **cmds[])
{
	int len = ft_len(cmds);
	int	pid[len];
	int	(*fd)[2];
	int i = 0;
	if (!ft_pipe(len - 1, fd))
		return (1);
	while(i < len)
	{
		pid[i] = fork();
		if (pid[i] == 0)
		{
			if (i==0)
			{
				if (dup2(fd[i][1], 1) == -1)
					return (1);
			}
			else if (i == len-1)
			{
				if (dup2(fd[i][1], 1) == -1)
					return (1);
			}
			else
			{
				if (dup2(fd[i-1][0], 0) == -1 || dup2(fd[i][1], 1))
					return (1);
			}
		}
	}
		i++;
}



int main()
{
	close();
	fork();
	execvp();
	dup2();
	pipe();
	/////////////////
	wait();
	exit();
}