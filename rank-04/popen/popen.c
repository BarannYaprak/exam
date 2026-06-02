#include<unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
int ft_popen(char **argv, char mod, char *com)
{
	int pipefd[2];
	int pid;
	int fd;

	pipe(pipefd);
	pid = fork();

	if (pid == 0)
	{
		if (mod == 'r')
		{
			close(pipefd[0]);
			dup2(pipefd[1], 1);
			close(pipefd[1]);
		}
		else
		{
			close(pipefd[1]);
			dup2(pipefd[0], 0);
			close(pipefd[0]);
		}
		execvp(com, argv);
		exit(EXIT_FAILURE);
	}
	if (mod == 'r')
	{
		close(pipefd[1]);
		fd = pipefd[0];
	}
	else
	{
		close(pipefd[0]);
		fd = pipefd[1];
	}
	return(fd);
}

int main(int ac, char **av)
{
	(void) ac;
	av++;
	int fd = ft_popen(av, 'w', "cat");
	//int status;
	write(fd, "merhaba\n", 8);
	//char str[500];
	// int size = read(fd, &str, 500);
	// str[size] = '\0';
	// printf("%s\n", str);
	//waitpid(pid, &status, 0);
	close(fd);
	return(0);
}
