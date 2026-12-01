#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>

pid_t pid;

int main(int argc, char **argv)
{
	pid_t pid_temp[3];
	pid_t pid_wait[3] = {0,0,0};
	int status[3];
	int i;
	int num_of_child;

	printf("[%d] running %s", pid = getpid(), argv[0]);
	for(i=1; i<argc; i++) {
		printf(" %s", argv[i]);
	}
	printf("\n");

	num_of_child = argc - 2;

	/* Implement code */
	for(i = 0; i < num_of_child; i++)
	{
		pid_temp[i] = fork();
		if(pid_temp[i] == -1) {
			printf("[%d] error: %s (%d)\n", pid, strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}
		else if(pid_temp[i] == 0) {
			int ret;
			pid = getpid();
			printf("[%d] changing process to 'grep -rn'\n", pid);
			ret = execlp("grep", "grep", "-rn", argv[i + 2], argv[1] , NULL);
			printf("[%d] ret = %d\n", pid, ret);
			return EXIT_FAILURE;
		}
	}

	for(;;) 
	{
		if(pid_wait[0] <= 0){
			pid_wait[0] = waitpid(pid_temp[0], status, WNOHANG);
		}
		if(pid_wait[1] <= 0){
			pid_wait[1] = waitpid(pid_temp[1], status+1, WNOHANG);
		}
		if(pid_wait[2] <= 0){
			pid_wait[2] = waitpid(pid_temp[2], status+2, WNOHANG);
		}
		if((pid_wait[0] != 0) && (pid_wait[1] != 0) && (pid_wait[2] != 0)){
			break;
		}
	}

	for(i=0; i<num_of_child; i++)
	{
		printf("pid %d has been terminated with status %d\n", pid_wait[i], status[i]);
	}

	return EXIT_SUCCESS;
}

