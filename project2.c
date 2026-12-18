#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>

int main() {
    int fd[2];
    char buffer[100];
    int i = 0;
    pipe(fd);

    if (pipe(fd) < 0) {
        perror("pipe");
        printf("ERROR");
    }
    int flags = fcntl(fd[0], F_GETFL, 0);
    fcntl(fd[0], F_SETFL, flags | O_NONBLOCK);
    fcntl(fd[1],F_SETFL,flags | O_NONBLOCK);

    printf("Forking\n");
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        printf("forking error");
    }

    if (pid == 0) {
        printf("I am child\n");
        close(fd[0]);
        dup2(fd[1],1);
        while (1) {
            fprintf(stdout, "(stdout):%ld %d\n", (long)time(NULL), i);
            fflush(stdout);
            i=i+1;
            sleep(1);
            fprintf(stderr, "(stderr):%ld %d\n", (long)time(NULL), i);
            fflush(stderr);
        }
        printf("I am child and i am dead now\n");
    } else {
        close(fd[1]);
        printf("I am parent");
        int j=0;
        while (1) {
            if(j<5){
                int n = read(fd[0], buffer,100);
                if (n > 0) {
                    printf("bytes read %d: %s", n, buffer);
                } else if (n == -1 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
                    printf("Non-blocking\n");
                } else {
                    printf("Read error %s", strerror(errno));
                    break;
            }
            sleep(1);
            j = j + 1;
        }
        close(fd[0]);
        printf("I am sacrificing myself for this child process\n");
        wait(NULL);
    }
    return 0;
}
}