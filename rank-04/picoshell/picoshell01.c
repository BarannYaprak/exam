#include<unistd.h>
#include<stdlib.h>
#include <sys/wait.h>
#include<stdio.h>

int    picoshell(char **cmds[])
{
	int	i = 0;
	int pid;
	int	fd[2];
	int in = 0;
	int status = 0;
	while(cmds[i])
	{
		if (cmds[i + 1])
		{
			if ((pipe(fd)) == -1)
			{
				printf("********  1  ***********\n");
				return (1);
			}
		}
		pid = fork();
		if (pid == -1)
			{
				printf("********  2  **********\n");
				return (1);
			}
		if (pid == 0)
		{
			if (in != 0)
			{
				if((dup2(in, 0)) == -1)
				{
					close(fd[0]);
					close(fd[1]);
					exit(EXIT_FAILURE);
				}
				close(in);
			}
			if (cmds[i + 1])
			{
				if((dup2(fd[1], 1)) == -1)
				{
					close(fd[0]);
					close(fd[1]);
					exit(EXIT_FAILURE);
				}
				close(fd[1]);
				close(fd[0]);
			}
			execvp(cmds[i][0], cmds[i]);
			exit(EXIT_FAILURE);
		}
		in = fd[0];
		close(fd[1]);
		i++;
	}
	while (wait(&status) > 0)
	{
		if (!WIFEXITED(status) || WEXITSTATUS(status))
		{
			printf("********  status:%d  ***********\n", status);
			return (1);
		}
	}
	return (0);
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