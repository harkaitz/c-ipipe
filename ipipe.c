#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/select.h>

#define BUF_SIZE 8192
#define NL "\n"

char const HELP[] =
    "Usage: ipipe COMMAND1 @@ COMMAND2"                                   NL
    ""                                                                    NL
    "Pipe COMMAND1 to COMMAND2, when one closes the other one is killed." NL;

int    p[2]    = { -1, -1 };
char **cmd1    = NULL;
char **cmd2    = NULL;
pid_t  pid1    = -1;
pid_t  pid2    = -1;

static void
fork1(void)
{
	pid1 = fork();
	if (pid1 < 0/*err*/) {
		perror("fork");
		exit(1);
	}
	if (pid1 == 0) {
		dup2(p[1], 1);
		close(p[0]);
		close(p[1]);
		execvp(cmd1[0], cmd1);
		perror("execvp");
		exit(127);
	}
}

static void
fork2(void)
{
	pid2 = fork();
	if (pid2 < 0/*err*/) {
		perror("fork");
		exit(1);
	}
	if (pid2 == 0) {
		dup2(p[0], 0);
		close(p[0]);
		close(p[1]);
		execvp(cmd2[0], cmd2);
		perror("execvp");
		exit(127);
	}
}

static void
xpipe(int pp[2])
{
	int e = pipe(pp);
	if (e==-1/*err*/) {
		perror("pipe");
		exit(1);
	}
}

int
main(int _argc, char **_argv)
{
	/* Print help. */
	if (_argc == 1 || !strcmp(_argv[1], "-h") || !strcmp(_argv[1], "--help")) {
		puts(HELP);
		return 0;
	}

	/* Get commands. */
	cmd1 = _argv+1;
	for (int i=1; _argv[i]; i++) {
		if (!strcmp(_argv[i], "@@")) {
			_argv[i] = NULL;
			cmd2 = _argv+i+1;
			break;
		}
	}
	if (!cmd1) {
		fprintf(stderr, "ipipe: error: Please specify a first command.\n");
		return 1;
	} else if (!cmd2) {
		fprintf(stderr, "ipipe: error: Please specify a second command.\n");
		return 1;
	}

	/* Create processes. */
	xpipe(p);
	fork1();
	fork2();
	close(p[0]);
	close(p[1]);

	/* Wait close. */
	int status = 0;
	pid_t cpid = wait(&status);
	if (pid1 != cpid) {
		kill(pid1, SIGINT);
	}
	if (pid2 != cpid) {
		kill(pid2, SIGINT);
	}
	wait(NULL);

	/* Get return code. */
	int ret = 0;
	if (WIFEXITED(status)) {
		ret = WEXITSTATUS(status);
	} else if (WIFSIGNALED(status)) {
		ret = 128 + WTERMSIG(status);
	} else {
		ret = 1;
	}

	return ret;
}
