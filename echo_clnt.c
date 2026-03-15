#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib,"ws2_32.lib");
#define BUF_SIZE 1024

void error_handling(char *message);

int main(int argc,char *argv[]){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);

    SOCKET clnt_sock;
    struct sockaddr_in serv_addr;
    char message[BUF_SIZE];
    int str_len;

    if(argc!=3){
        printf("Usage: %s <IP><port>\n",argv[0]);
        exit(1);
    }

    clnt_sock=socket(AF_INET,SOCK_STREAM,0);
    if(clnt_sock==INVALID_SOCKET){
        error_handling("socket() error");
    }

    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=inet_addr(argv[1]);
    serv_addr.sin_port=htons(atoi(argv[2]));

    if(connect(clnt_sock,(struct sockaddr*)&serv_addr,sizeof(serv_addr))==INVALID_SOCKET){
        error_handling("connect() error");
    }
    str_len=strlen(message);

    while(1){
        fputs("Press 'Q' or 'q' to quit",stdout);
        fputc('\n',stdout);
        fgets(message,BUF_SIZE,stdin);
        if(!strcmp(message,"Q\n") || !strcmp(message,"q\n")){
            break;
        }
        send(clnt_sock,message,strlen(message),0);
        str_len=recv(clnt_sock,message,sizeof(message)-1,0);
        message[str_len]='\0';
        printf("Message: %s\n",message);
    }
    closesocket(clnt_sock);
    WSACleanup();
    return 0;
}
void error_handling(char *message){
    fputs(message,stderr);
    fputc('\n',stderr);
    exit(1);
}