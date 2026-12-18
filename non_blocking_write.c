#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    int n;
    char buffer[100];

    if (pipe(fd) == -1) {
        printf("pipe failed: %s\n", strerror(errno));
        return 1;
    }

    // Set the read end of the pipe to non-blocking mode
    fcntl(fd[0], F_SETFL, fcntl(fd[0], F_GETFL) | O_NONBLOCK);

    // Open (or create) sparsh.txt; everything read from the pipe is written here
    int file = open("sparsh.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file == -1) {
        printf("open sparsh.txt failed: %s\n", strerror(errno));
        return 1;
    }

    // write() is unbuffered, so this line is printed once even after fork()
    write(1, "Before reading\n", 15);

    pid_t pid = fork();
    if (pid < 0) {
        printf("fork failed: %s\n", strerror(errno));
        return 1;
    }

    if (pid == 0) {
        /* ---------- CHILD: WRITER ---------- */
        close(fd[0]);            // child doesn't read from the pipe
        close(file);             // child doesn't touch the file

        while (1) {
            write(1, "enter text : ", 13);
            n = read(0, buffer, sizeof(buffer));   // read from keyboard (stdin)
            if (n == -1) {
                printf("stdin read failed: %s\n", strerror(errno));
                break;
            }
            if (n == 0)          // Ctrl+D pressed -> stop writing
                break;

            if (write(fd[1], buffer, n) == -1) {   // send it into the pipe
                printf("pipe write failed: %s\n", strerror(errno));
                break;
            }
            usleep(50000);       // small pause so the parent's output appears before the next prompt
        }

        close(fd[1]);            // closing the write end gives the parent EOF
        exit(0);
    }

    /* ---------- PARENT: NON-BLOCKING READER ---------- */
    close(fd[1]);                // parent doesn't write to the pipe

    while (1) {
        n = read(fd[0], buffer, sizeof(buffer));
        if (n == -1) {
            // Tell a real error apart from "no data yet"
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                // No data available (non-blocking): try again after 10 ms
                usleep(10000);
                continue;
            } else {
                printf("Read failed: %s\n", strerror(errno));
                break;           // real error
            }
        } else if (n == 0) {
            printf("End of file reached\n");
            break;               // writer closed its end (Ctrl+D)
        } else {
            write(1, "Data read: ", 11);
            write(1, buffer, n);     
            write(file, buffer, n);   // save the same data into sparsh.txt
        }
    }

    close(fd[0]);
    close(file);
    wait(NULL);                  
    return 0;
}