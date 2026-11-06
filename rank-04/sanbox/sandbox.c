#include<unistd.h>
#include<sys/wait.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
static volatile sig_atomic_t pid_timeout = 0;
static volatile sig_atomic_t pid = -1;
static void alarm_handler(int sig);

int sandbox(void (*f)(void), unsigned int timeout, bool verbose)
{
	int	status;
	char *sigdes;
	struct sigaction sa;

	pid = fork();
	pid_timeout = 0;
	if (pid < 0)
		return (-1);
	if (pid == 0)
	{
		f();
		exit(0);
	}
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = alarm_handler;
    if (sigaction(SIGALRM, &sa, NULL) == -1)
    {

		kill(pid, SIGKILL);
		waitpid(pid, NULL, 0);
		pid = -1;
		return -1;
    }
	alarm(timeout);
	if (waitpid(pid, &status, WUNTRACED) == - 1)
	{
		if (!pid_timeout)
		{
			kill(pid, SIGKILL);
			pid = -1;
			return (-1);
		}
	}
	alarm(0);
	if (pid_timeout)
	{
		if (verbose)
			printf("Bad function: timed out after %d seconds\n", timeout);
		pid = -1;
		return (0);
	}
	if (WIFSIGNALED(status))
	{
		if (verbose)
		{
			sigdes = strsignal(WTERMSIG(status));
			printf("Bad function: %s\n", sigdes);
		}
		pid = -1;
		return (0);
	}
	if (WIFSTOPPED(status))
	{
		if (verbose)
		{
			sigdes = strsignal(WSTOPSIG(status));
			kill(pid, SIGKILL);
			waitpid(pid, &status, 0);
			printf("Bad function: %s\n", sigdes);
		}
		pid = -1;
		return (0);
	}
	if (WIFEXITED(status))
	{
		if (WEXITSTATUS(status) == 0)
		{
			if (verbose)
				printf("Nice function!\n");
			pid = -1;
			return (1);
		}
		else
		{
			if (verbose)
				printf("Bad function: exited with code %d\n", WEXITSTATUS(status));
			pid = -1;
			return (0);
		}
	}
	pid = -1;
	return(1);
}

static void alarm_handler(int sig)
{
	(void) sig;
	pid_timeout = 1;
	if (pid > 0)
		kill(pid, SIGKILL);
}

void ok_f(void)
{
	printf("noice. ");
}

void inf_f(void)
{
	while (1)
		;
}

void bad_exit(void)
{
	exit(41);
}

void suicide_f(void)
{
    kill(getpid(), SIGKILL);
    sleep(10);
}

void fast_print_f(void)
{
    printf("fast_print_f executed\n");
}

void abort_f(void)
{
    abort();
}

void stop_f(void)
{
    raise(SIGSTOP);
    sleep(10);
}

void segfault_f(void)
{
    int *p = NULL;
    *p = 42;
}

void cancel_alarm(void)
{
	struct sigaction ca;
	ca.sa_handler = SIG_IGN;
	sigaction(SIGALRM, &ca, NULL);

	sleep(5);
	printf("f waited 5 seconds, should be terminated before by alarm set in parent process if timeout < 5\n");
}

void leak_f(void)
{
	int *p = NULL;
	*p = 4;
}

void test_func(void (*f)(void), unsigned int timeout, const char* name)
{
    printf("==== Test : %s (timeout %us) ====\n", name, timeout);
    int res = sandbox(f, timeout, true);
    printf("Result = %d\n\n", res);
}

int main(void)
{
    test_func(ok_f, 2, "ok_f (nice function, immediate return)");

    test_func(inf_f, 2, "inf_f (infinite loop, should timeout)");

    test_func(bad_exit, 2, "bad_exit (exit with code 41)");

    test_func(cancel_alarm, 2, "cancel_alarm (ignore SIGALRM, sleep 5s)");

    test_func(segfault_f, 2, "segfault_f (segmentation fault)");

    test_func(abort_f, 2, "abort_f (abort signal SIGABRT)");

    test_func(stop_f, 2, "stop_f (stops self with SIGSTOP, never continues)");

    test_func(suicide_f, 2, "suicide_f (kills self with SIGKILL)");

    test_func(fast_print_f, 2, "fast_print_f (quick print + return 0)");

    return 0;
}