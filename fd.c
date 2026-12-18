#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
int main(){
    char text[100];
    int fd;
    int n;
    write(1,"enter text:",11);
    n=read(0,text,100);

    fd=open("sparsh.txt", O_WRONLY| O_APPEND);
    if(fd==-1){
        write(2,"error\n",7);
        return 1;
    }
    write(fd,text,n);
    close(fd);
    fd=open("sparsh.txt",O_RDONLY| O_APPEND);
    n=read(fd,text,100);
    close(fd);
    write(1,"file has:",11);
    write(1,text,n);
    return 0;
}



#include<stdio.h>
#include<unistd.h>

int main(){
    int fd[2];
    char buf[20];

    pipe(fd);
    write(fd[1],"hello world\n",12);   // write to end
    int n=read(fd[0],buf,20);          // read from start
    write(1,buf,n);                    // print it
    return 0;
}

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

int main() {
    int fd;
    char text[100];

    write(1, "enter text: ", 12);
    ssize_t bytes_read = read(0, text, sizeof(text)); // Read user input

    while (1) {
        // O_CREAT creates the file if missing; 0644 sets read/write permissions
        fd = open("sparsh.txt", O_WRONLY | O_APPEND | O_CREAT | O_NONBLOCK, 0644);

        if (fd == -1) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                printf("file is busy, lets try again after 10ms\n");
                usleep(10000);
                continue;
            } else {
                perror("error opening file"); // Prints the exact system error
                return 1;
            }
        }

        // File opened successfully: write input and close
        if (bytes_read > 0) {
            write(fd, text, bytes_read);
        }
        close(fd);
        return 0;
    }
}
