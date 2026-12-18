#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
#include<string.h>
#include<errno.h>

int main(){
    char text[100];
    int fd;
    int n;
    int pipe1[2];
    int pipe2[2];

    if(pipe(pipe1)==-1 || pipe(pipe2)==-1){
        printf("%s\n",strerror(ENOENT));
        return 1;
    }
    pid_t pid=fork();
    if(pid<0){
        printf("%s\n",strerror(ENOENT));
        return 1;
    }
    if(pid>0){
        close(pipe1[0]);
        close(pipe2[1]);
        write(pipe1[1],"enter text: ",13);
        n=read(pipe2[0],text,100);
        fd=open("sparsh.txt", O_WRONLY| O_APPEND);
        if(fd==-1){
            printf("%s\n",strerror(ENOENT));
            return 1;
        }   
        write(fd,text,n);
        close(fd);
        fd=open("sparsh.txt",O_RDONLY| O_APPEND);
        n=read(fd,text,100);
        close(fd);
        write(pipe1[1],"file has: ",11);
        write(pipe1[1],text,n); 
     }
}
/* #include<stdio.h>
#include<unistd.h>

int main(){
    int fd[2];
    char buf[20];

    pipe(fd);
    write(fd[1],"hello world",12);   // write to end (12 = 11 letters + '\0')
    read(fd[0],buf,20);              // read from start into buf
    printf("%s\n",buf);              // print what was read
    return 0;
}

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>    // Added for strerror()
#include <sys/wait.h>  // Added for wait()

int main() {
    int n;
    char buf[20];      // Changed from int to char
    int pipefd[2];

    // 1. Initialize the pipe BEFORE calling fork()
    if (pipe(pipefd) == -1) {
        fprintf(stderr, "Pipe error: %s\n", strerror(errno));
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        fprintf(stderr, "Fork error: %s\n", strerror(errno));
        return 1;
    } 
    else if (pid > 0) {
        /* Parent: Writes to the pipe */
        /*close(pipefd[0]);                       // Close unused read end
        write(pipefd[1], "hello world\n", 12);  // Write to write end
        close(pipefd[1]);                       // Close write end when done
        wait(NULL);                             // Wait for child to finish
    } 
    else {
        /* Child (pid == 0): Reads from the pipe */
        close(pipefd[1]);                       // Close unused write end
        n = read(pipefd[0], buf, sizeof(buf));  // Read from read end
        if (n > 0) {
            write(1, buf, n);                   // Print to stdout (fd 1)
        }
        close(pipefd[0]);                       // Close read end when done
    }

    return 0;
}
/*#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

int main(void) {
    char buf[20];
    ssize_t n;
    int pipefd[2][2]; // Array to hold 2 separate pipes

    printf("Creating 2 pipes\n");
    for (int i = 0; i < 2; i++) {
        if (pipe(pipefd[i]) == -1) {
            printf("%s\n", strerror(errno));
            return 1;
        }
    }

    // 1. Write loop: write to each pipe and close its write-end
    for (int i = 0; i < 2; i++) {
        write(pipefd[i][1], "hello world\n", 12);
        close(pipefd[i][1]); // Close write-end so reader sees EOF after reading
    }

    // 2. Read loop: read from each pipe and print to stdout (fd 1)
    for (int i = 0; i < 2; i++) {
        n = read(pipefd[i][0], buf, sizeof(buf));
        if (n > 0) {
            write(1, buf, n);
        }
        close(pipefd[i][0]); // Close read-end when done
    }

    return 0;
}
*/

