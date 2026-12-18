#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
int pipe(int pipefd[2]);
int main(){
    char buf[20];
    int n;
    int pipefd[2];
    pipe(pipefd);
    write(pipefd[1],"HI DAI ",9);
    n=read(pipefd[0],buf,20);
    printf("%s\n",buf);
    return 0;
}
