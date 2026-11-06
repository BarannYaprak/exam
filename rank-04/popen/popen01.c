#include<unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>

int ft_popen(const char *file, char *const argv[], char type)
{
	int 	fd[2];
	pid_t	pid;
	int		f;

	if ((pipe(fd)) == -1)
		return (-1);
	pid = fork();
	if (pid == -1)
		return (-1);
	if (type == 'r')
	{
		if (pid == 0)
		{
			close(fd[0]);
			dup2(fd[1], 1);
			close(fd[1]);
			execvp(file, argv);
			exit(EXIT_FAILURE);
		}
		close(fd[1]);
		f = fd[0];
	}
	if (type == 'w')
	{
		if (pid == 0)
		{
			close(fd[1]);
			dup2(fd[0], 0);
			close(fd[0]);
			execvp(file, argv);
			exit(EXIT_FAILURE);
		}
		close(fd[0]);
		f = fd[1];
	}
	return (f);
}

int main()
{

	int		fd = ft_popen("cat", (char *const []){"cat", "-e", NULL}, 'r');
	char	buf[500];
	//int status;
	//write(fd, "merhaba\n", 8);
	read(fd, buf, 100);
	printf("%s", buf);
	//char str[500];
	// int size = read(fd, &str, 500);
	// str[size] = '\0';
	// printf("%s\n", str);
	//waitpid(pid, &status, 0)
	// while(1)
	// {
	// 	continue;
	// }
	close(fd);
	//wait(NULL);
	return(0);
}