#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
#include<errno.h>
#include<sys/wait.h>
int main(){
    char text[100];
    int fd;
    int n;
    char buffer[100];
    pipe(fd);
    fcntl(fd[0], F_SETFL, O_NONBLOCK); // Set the read end of the pipe to non-blocking mode
    fcntl(fd[1], F_SETFL, O_NONBLOCK); // Set the read end of the pipe to non-blocking mode
    printf("before reading");
    pid_t pid = fork();
    if(pid<0){
        printf("fork failed: %s\n", strerror(errno));
        return 1;
    }
    if(pid>0) {
        printf("this is child and opening file ");
        fd=open("sparsh.tx t", O_WRONLY| O_APPEND);
        while(1){
            if(fd==-1){
                if(errno==EAGAIN || errno==EWOULDBLOCK){
                    printf("file is busy ");
                    usleep(10000);
                    continue;
                }
                else{
                    printf("error");
                }
            }
            break;
        }
        write(fd,text,byte_in);
        close(fd);
    wait(NULL);
    }

    while (1) {
        n = read(fd[0], buffer, 100);
        if (n == -1) {
            printf("This is a real error or the read is blocking\n");
            //We need to differentiate between a real error and a blocking read. If the read is blocking, we can continue to try reading again later. If it's a real error, we should handle it appropriately.
            if (errno == EAGAIN || errno == EWOULDBLOCK ) {
                printf("No data available (non-blocking)\n");
             //read blocked, lets try again later after sleeping for a 10ms
                usleep(10000); // Sleep for 10 milliseconds before trying again
            } else {
                perror("Read failed");
                break; // Exit the loop on a real error
            }
        } else if (n == 0) {
            printf("End of file reached\n");
            break; // Exit the loop if end of file is reached
        } else {
            printf("Data read: %.*s\n", n, buffer); // Print the data read
        }
    }
    return 0;
}
