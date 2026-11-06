#include<stdlib.h>
#include<unistd.h>
#include<sys/wait.h>
//close, fork, wait, exit, execvp, dup2, pipe

int    picoshell(char **cmds[])
{
	int	i = 0;
	int	in = 0;
	int pid;
	int fd[2];
	int status;
	int	flag = 0;
	while(cmds[i])
	{
		if (cmds[i+1])
		{
			if (pipe(fd) == -1)
			{
				if (in != 0)
					close(in);
				flag = 1;
				break;
			}
		}
		pid = fork();
		if (pid == -1)
		{
			if (cmds[i+1])
			{
				close(fd[0]);
				close(fd[1]);
			}
			if (in != 0)
				close(in);
			flag = 1;
			break;
		}
		if (pid == 0)
		{
			if(dup2(in, 0) == -1)
			{
				if (cmds[i+1])
				{
					close(fd[0]);
					close(fd[1]);
				}
				if (in != 0)
					close(in);
				exit(EXIT_FAILURE);
			}
			if (in != 0)
				close(in);
			if (cmds[i+1])
			{
				if(dup2(fd[1], 1) == -1)
				{
					close(fd[0]);
					close(fd[1]);
					exit(EXIT_FAILURE);
				}
			}
			if (cmds[i+1])
			{
				close(fd[0]);
				close(fd[1]);
			}
			execvp(cmds[i][0], cmds[i]);
			exit(EXIT_FAILURE);
		}
		if (in != 0)
			close(in);
		if (cmds[i+1])
		{
			close(fd[1]);
			in = fd[0];
		}
		i++;
	}
	while(wait(&status) > 0)
	{
		if(!WIFEXITED(status) || WEXITSTATUS(status))
			flag = 1;
	}
	return (flag);
}

#include <stdio.h>
int main(void)
{
    write(1, "Test picoshell_short\n", 21);
    char *cmd1[] = {"/bin/ls", "deneme", NULL};
    // char *cmd1[] = {"/bin/ls", NULL};
    char *cmd2[] = {"/usr/bin/grep", "0", NULL};
    char **cmds[] = {cmd1, cmd2, NULL};

    int result = picoshell(cmds);
    printf("picoshell returned %d\n", result);

    return (0);
}