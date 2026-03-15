#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#define BUF_SIZE 30

void write_message(int clnt_sock);
void read_message(int clnt_sock);
void error_handling(char *message);

int main(int argc,char *argv[]){

    if(argc!=3){
        printf("Usage: %s <IP> <Port>\n",argv[0]);
        exit(1);
    }

    int clnt_sock;
    struct sockaddr_in serv_addr;
    pid_t pid;

    clnt_sock=socket(AF_INET,SOCK_STREAM,0);
    if(clnt_sock==-1){
        error_handling("socket() error");
    }

    memset(&serv_addr,0,sizeof(serv_addr));
    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=inet_addr(argv[1]);
    serv_addr.sin_port=htons(atoi(argv[2]));

    if(connect(clnt_sock,(struct sockaddr*)&serv_addr,sizeof(serv_addr))==-1){
        error_handling("connect() error");
    } 

    pid=fork();
    if(pid==0){
        write_message(clnt_sock);
    }
    if(pid>0){
        read_message(clnt_sock);
    }
    close(clnt_sock);
    return 0;
}
void write_message(int clnt_sock){
    char message[BUF_SIZE];
    printf("Enter a message\n");
    fgets(message,BUF_SIZE,stdin);
    write(clnt_sock,message,strlen(message));
    //shutdown(clnt_sock,SD_SEND);
}
void read_message(int clnt_sock){
    char message[BUF_SIZE];
    int str_len;
    str_len=read(clnt_sock,message,BUF_SIZE);
    printf("Message : %s\n",message);
    write(clnt_sock,"Thank You",10);
}
void error_handling(char *message){
    fputs(message,stderr);
    fputc('\n',stderr);
    exit(1);
}