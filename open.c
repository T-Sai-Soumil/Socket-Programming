#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

void error_handling(char *message);

int main(){
    int fd;
    char message[]="Hello World";
    fd=open("data.txt",O_CREAT,O_WRONLY,O_TRUNC);
    if(fd==-1){
        error_handling("open() error");
    }
    printf("file descriptor: %d",fd);
    if(write(fd,message,sizeof(message))==-1){
        error_handling("write() error");
    }
    close(fd);
    return 0;
}
void error_handling(char *message){
    fputs(message,stderr);
    fputc('\n',stderr);
    exit(1);
}