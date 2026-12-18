
#include <stdio.h>
#include <unistd.h>
#include<sys/wait.h>
#include<time.h>

int main() {

    int fd[2];
    char buffer[100];
    int i;
    pipe(fd);
    pid_t pid = fork();
    if (pid == 0) {
        close(fd[0]);
        close(1);
        dup(fd[1]);
        while(1){
            printf(" stdout: %ld %d\n", (long)time(NULL), i);
            fflush(stdout);
            i=i+1;
            usleep(100000);
        }
    }
    else{
        close(fd[1]);
        for(int j=0;j<5;j++){
            int n=read(fd[0],buffer,100);
            if(n>0){
                buffer[n]='\n';
                printf("%s",buffer);
                write(1,buffer,n);
                usleep(100000);
            }
        }
        close(fd[0]);
        wait(NULL);
    }
    return 0;    
}    