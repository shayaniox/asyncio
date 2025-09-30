#include "errfunc.h"
#include "log.h"
#include <errno.h>
#include <limits.h>
#include <poll.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/poll.h>
#include <sys/select.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

void use_select(char *buf);
void use_poll(char *buf);

void usageError(const char *progName)
{
    fprintf(stderr, "Usage: %s pollnum writenum\n", progName);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
    info("argc: %d", argc);

    if (argc < 3) {
        err_exit("FUCK YOU. YOU MUST PROVIDE AT LEAST ONE INTEGER");
    }

    long int pollval = strtol(argv[1], NULL, 10);
    if (pollval == LONG_MIN || pollval == LONG_MAX || errno == ERANGE)
        usageError(argv[0]);

    int pollnum = (int)pollval;
    info("the pollnum value: %d", pollnum);

    long int writeval = strtol(argv[2], NULL, 10);
    if (writeval == LONG_MIN || writeval == LONG_MAX || errno == ERANGE)
        err_exit("failed to convert the value: %s", argv[1]);

    int (*pipefds)[2] = calloc(pollnum, sizeof(int[2]));
    if (pipefds == NULL)
        err_exit("failed to calloc pipefds");

    struct pollfd *pollfds = calloc(pollnum, sizeof(struct pollfd));
    if (pollfds == NULL)
        err_exit("failed to calloc pollfds");

    int writenum = (int)writeval;
    info("the writenum value: %d", writenum);

    for (int i = 0; i < pollnum; i++)
        if (pipe(pipefds[i]) == -1)
            err_exit("failed to create pipe");

    srand((int)time(NULL));
    for (int i = 0; i < writenum; i++) {
        int fd = rand() % pollnum;
        info("Writing to fd: %d, read fd: %d", pipefds[fd][1], pipefds[fd][0]);
        if (write(pipefds[fd][1], "a", 1) == -1)
            err_exit("failed to write to pipe: %d", fd);
    }

    for (int i = 0; i < pollnum; i++) {
        pollfds[i].fd = pipefds[i][0];
        pollfds[i].events = POLLIN;
    }

    int ready = poll(pollfds, pollnum, 0);
    if (ready == -1) {
        err_exit("failed to call poll syscall");
    }

    for (int i = 0; i < pollnum; i++) {
        if (pollfds[i].revents & POLLIN) {
            info("the poll fd: %d is ready to read", pollfds[i].fd);
        }
    }

    free(pipefds);
    free(pollfds);

    return EXIT_SUCCESS;
}

void use_select(char *buf)
{
    int nfds = 1; // Only recored the stdin
    fd_set readfds, writefds;
    struct timeval timeout;
    timeout.tv_sec = 0;
    timeout.tv_usec = 0;

    FD_ZERO(&readfds);
    FD_ZERO(&writefds);
    FD_SET(STDIN_FILENO, &readfds);

    int ready = select(nfds, &readfds, &writefds, NULL, &timeout);
    if (ready == -1)
        err_exit("error on select syscall");
    else if (ready == 0)
        err_exit("You didn't type the input and timeout reached");

    for (int fd = 0; fd < nfds; fd++) {
        if (FD_ISSET(fd, &readfds)) {
            info("read is ready for %d", fd);
        }
        else if (FD_ISSET(fd, &writefds)) {
            info("write is ready for %d", fd);
        }
    }

    memset(buf, 0, 10);
    ssize_t readnum = read(STDIN_FILENO, buf, 10);
    if (readnum == -1)
        err_exit("failed to read from stdin");

    printf("The message: %.*s\n", 10, buf);

    printf("timeout after select() %ld.%03ld\n", timeout.tv_sec, timeout.tv_usec / 10000);
}

void use_poll(char *buf)
{
    printf("the buf: %s", buf);
}
