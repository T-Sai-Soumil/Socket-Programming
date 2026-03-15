#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#define BUF_SIZE 30

void error_handling(char *message);
int main(int argc,char *argv[]){

    if(argc!=3){
        printf("Usage: %s <IP><Port>\n",argv[0]);
        exit(1);
    }

    int clnt_sock;
    struct sockaddr_in serv_addr;
    char message[BUF_SIZE];
    int str_len;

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

    while(1){
        printf("Enter a message:\n");
        fgets(message,BUF_SIZE,stdin);
        write(clnt_sock,message,strlen(message));
        str_len=read(clnt_sock,message,BUF_SIZE);
        if(str_len==0){
            break;
        }
        message[str_len]='\0';
        printf("Message from server : %s\n",message);
        printf("If you want to quit , enter 'Q' or 'q'\n");
        fgets(message,BUF_SIZE,stdin);
        if((!strcmp(message,"Q\n")) || (!strcmp(message,"q\n"))){
            break;
        }
    }
    close(clnt_sock);
    return 0;
}
void error_handling(char *message){
    fputs(message,stderr);
    fputc('\n',stderr);
    exit(1);
}