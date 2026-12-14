#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

#define MAX_MESSAGE_LENGTH 8192

int main(void)
{
	int fd;
	char msg[MAX_MESSAGE_LENGTH] = {"Hello World Homework!!!"};

	fd = open("/dev/kmsg", O_WRONLY);
	if(fd == -1) {
		printf("kmsgtest: %s (%d)\n", strerror(errno), __LINE__);
		return EXIT_FAILURE;
	}

	if(write(fd, msg, strlen(msg)) == -1) {
		printf("kmsgtest: %s (%d)\n", strerror(errno), __LINE__);
		return EXIT_FAILURE;
	}
	close(fd);

	fd = open("/dev/kmsg", O_RDONLY | O_NONBLOCK);
	if(fd == -1) {
		printf("kmsgtest: %s (%d)\n", strerror(errno), __LINE__);
		return EXIT_FAILURE;
	}
	for(;;){
		if(read(fd, msg, MAX_MESSAGE_LENGTH) == -1) {
			printf("kmsgtest: %s (%d)\n", strerror(errno), __LINE__);
			return EXIT_FAILURE;
		}
		else{
			printf("%s\n", msg);
		}
	}
	close(fd);

	return EXIT_SUCCESS;
}
