#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s web-BerkStan.txt\n", argv[0]);
        return 1;
    }

    int fd[2];

    if (pipe(fd) == -1) {
        printf("Pipe creation failed: %s\n", strerror(errno));
        return 1;
    }

    fcntl(fd[0], F_SETFL, O_NONBLOCK);
    fcntl(fd[1], F_SETFL, O_NONBLOCK);

    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed: %s\n", strerror(errno));
        return 1;
    }

    if (pid == 0) {
        close(fd[0]);

        int file_fd = open(argv[1], O_RDONLY | O_NONBLOCK);
        if (file_fd == -1) {
            printf("[Child] Error opening %s: %s\n", argv[1], strerror(errno));
            close(fd[1]);
            exit(1);
        }

        char file_buf[100];
        ssize_t bytes_read;

        while (1) {
            bytes_read = read(file_fd, file_buf, sizeof(file_buf));

            if (bytes_read == -1) {
                if (errno == EAGAIN || errno == EWOULDBLOCK) {
                    printf("[Child] File read busy, retrying in 10ms...\n");
                    usleep(10000);
                    continue;
                }
                printf("[Child] File read error: %s\n", strerror(errno));
                break;
            } 
            else if (bytes_read == 0) {
                break;
            }

            ssize_t total_written = 0;
            while (total_written < bytes_read) {
                ssize_t w = write(fd[1], file_buf + total_written, bytes_read - total_written);
                if (w == -1) {
                    if (errno == EAGAIN || errno == EWOULDBLOCK) {
                        printf("[Child] Pipe buffer full, retrying in 10ms...\n");
                        usleep(10000);
                        continue;
                    }
                    printf("[Child] Pipe write error: %s\n", strerror(errno));
                    close(file_fd);
                    close(fd[1]);
                    exit(1);
                }
                total_written += w;
            }
        }

        close(file_fd);
        close(fd[1]);
        exit(0);
    } 
    else {
        close(fd[1]);

        char pipe_buf[100];
        ssize_t n;

        printf("[Parent] Reading contents of '%s' from pipe...\n\n", argv[1]);

        while (1) {
            n = read(fd[0], pipe_buf, sizeof(pipe_buf));

            if (n == -1) {
                if (errno == EAGAIN || errno == EWOULDBLOCK) {
                    printf("[Parent] Pipe empty, waiting 10ms...\n");
                    usleep(10000);
                    continue;
                }
                printf("\n[Parent] Read error: %s\n", strerror(errno));
                break;
            } 
            else if (n == 0) {
                printf("\n[Parent] Finished reading everything from pipe.\n");
                break;
            } 
            else {
                write(1, pipe_buf, n);
            }
        }

        close(fd[0]);
        wait(NULL);
    }

    return 0;
}
