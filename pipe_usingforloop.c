#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
#include<string.h>
#include<errno.h>
#include<sys/wait.h>
int main(){
    char buf[20];
    int n;
    int pipefd[2][2]; // Array to hold 2 separate pipes
    printf("Creating 2 pipes\n");
    for(int i=0;i<2;i++){
        if(pipe(pipefd[i])==-1){
            printf("%s\n",strerror(errno));
            return 1;
        }
    }
    //write loop 
    printf("writing to pipes\n");
    for(int i=0;i<2;i++){    
            write(pipefd[i][1],"hello world\n",20);   // write to end
            close(pipefd[i][1]);
            wait(NULL);
        }
    //read loop
    for(int i=0;i<2;i++){
            n=read(pipefd[i][0],buf,20);          // read from start
            printf("reading from pipe %d\n",i+1);
            if(n>0){
                write(1,buf,n);                   // print it
            }
            close(pipefd[i][0]);  
    }
    return 0;   
}
