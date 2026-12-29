#include<unistd.h>
#include<stdlib.h>
#include<sys/wait.h>

int begin(int fd[2], char **cmds)
{
	int pid;

	pid = fork();
	if (pid == -1)
	{
		close(fd[0]);
		close(fd[1]);
		return (1);
	}
	if (pid == 0)
	{
		if(dup2(fd[1], 1) == -1)
		{
			close(fd[0]);
			close(fd[0]);
			exit(EXIT_FAILURE);
		}
		close(fd[0]);
		close(fd[1]);
		execvp(*cmds, cmds);
		exit(EXIT_FAILURE);
	}
	close(fd[1]);
	return (0);
}

int mid(int in, int fd[2], char **cmds)
{
	int pid;

	pid = fork();
	if (pid == -1)
	{
		close(fd[0]);
		close(fd[1]);
		close(in);
		return (1);
	}
	if (pid == 0)
	{
		if(dup2(fd[0], 0) == -1)
		{
			close(fd[0]);
			close(fd[0]);
			close(in);
			exit(EXIT_FAILURE);
		}
		if(dup2(fd[1], 1) == -1)
		{
			close(fd[0]);
			close(fd[0]);
			close(in);
			exit(EXIT_FAILURE);
		}
		close(in);
		close(fd[0]);
		close(fd[1]);
		execvp(*cmds, cmds);
		exit(EXIT_FAILURE);
	}
	close(in);
	close(fd[1]);
	return (0);
}

int end(int in, char **cmds)
{
	int pid;

	pid = fork();
	if (pid == -1)
	{
		close(in);
		return (1);
	}
	if (pid == 0)
	{
		if(dup2(in, 0) == -1)
		{
			close(in);
			exit(EXIT_FAILURE);
		}
		close(in);
		execvp(*cmds, cmds);
		exit(EXIT_FAILURE);
	}
	close(in);
	return (0);
}

int    picoshell(char **cmds[])
{
	int i = 0;
	int	flag = 0;
	int status;
	int fd[2];
	int in = 0;
	if(!***cmds)
		return (0);
	while(cmds[i])
	{
		if(cmds[i + 1])
			pipe(fd);
		if(i == 0 && cmds[i + 1])
			flag = begin(fd, cmds[i]);
		else if(!cmds[i + 1])
			flag = end(in, cmds[i]);
		else
			flag = mid(in, fd, cmds[i]);
		if(flag)
			break;
		if(cmds[i + 1])
			in = fd[0];
		i++;
	}
	while(wait(&status) > 0)
	{
	}
	return (flag);
}

#include <stdio.h>
int main(void)
{
    char *cmd1[] = {"/bin/ls", "deneme", NULL};
    // char *cmd1[] = {"/bin/ls", NULL};
    char *cmd2[] = {"/usr/bin/grep", "0", NULL};
    char **cmds[] = {cmd1, cmd2, NULL};

    int result = picoshell(cmds);
    printf("picoshell returned %d\n", result);

    return 0;
}