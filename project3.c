
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <sys/wait.h>
int main() {
    int fd[2];
    int i = 0;
    int j = 0;
    if (pipe(fd) == -1)
        return 1;
    pid_t pid = fork();
    if (pid == 0) {
        close(fd[0]);
        close(1);
        dup(fd[1]);
        while (1) {
            fprintf(stdout, "%ld %d\n", (long)time(NULL), i);
            fflush(stdout);
            i=i+1;
            usleep(100000);
            fprintf(stderr, "%ld %d\n", (long)time(NULL), j);
            fflush(stderr);
            j=j+1;
            usleep(100000);
        }
        close(fd[1]);
    }
    else if (pid > 0) {
        close(fd[1]);
        // Parent le read gardaina
        close(fd[0]);
        wait(NULL);
    }
    return 0;
}
