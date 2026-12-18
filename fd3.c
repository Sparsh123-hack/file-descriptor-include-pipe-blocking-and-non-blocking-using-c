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
        printf("%s\n",strerror(errno));                   
        return 1;
    }
    printf("pipe1[0]: %d pipe1[1]: %d\n",pipe1[0],pipe1[1]);
    return 0;
    
    pid_t pid=fork();
    if(pid<0){
        printf("%s\n",strerror(errno));                   
        return 1;
    }
    if(pid>0){
        /*I am the parent*/
        close(pipe1[0]); //We are the parent so we will only write to pipe1 
        close(pipe2[1]); //We are the parent so we will only read from pipe2
        write(pipe1[1],"enter text: ",12);    
        
    
        n=read(pipe2[0],text,100);
        fd=open("sparsh.txt", O_WRONLY|O_APPEND);  
        if(fd==-1){
            printf("%s\n",strerror(errno));               
            return 1;
        }   
        write(fd,text,n);
        close(fd);
        fd=open("sparsh.txt",O_RDONLY);                   
        n=read(fd,text,100);
        close(fd);
        write(pipe1[1],"file has: ",10);                  
        write(pipe1[1],text,n); 
        close(pipe1[1]);                                 
    }
    else{  
        /*I am the child*/                                              
        close(pipe1[1]);
        close(pipe2[0]);
        n=read(pipe1[0],text,100);
        write(1,text,n);     
        n=read(0,text,100);
        write(pipe2[1],text,n); 
        while((n=read(pipe1[0],text,100))>0)
        write(1,text,n);
    }
    return 0;
}