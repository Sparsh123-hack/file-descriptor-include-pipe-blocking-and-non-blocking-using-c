#include <stdio.h>
#include <unistd.h>

int main() {
    int fd[2];
    char buffer[100];
    pipe(fd);
    printf("Before reading\n");
    read(fd[0], buffer, 100);
    printf("After reading\n");
    return 0;
}
git remote add origin https://github.com/Sparsh123-hack/file-descriptor-include-pipe-blocking-and-non-blocking-using-c.git
git branch -M main
git push -u origin main