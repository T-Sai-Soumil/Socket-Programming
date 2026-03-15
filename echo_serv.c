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

    if(argc!=2){
        printf("Usage: %s <port>\n",argv[0]);
        exit(1);
    }

    SOCKET serv_sock;
    SOCKET clnt_sock;
    int str_len;

    struct sockaddr_in serv_addr;
    struct sockaddr_in clnt_addr;
    socklen_t clnt_addr_size;

    char message[BUF_SIZE];

    serv_sock=socket(AF_INET,SOCK_STREAM,0);
    if(serv_sock==INVALID_SOCKET){
        error_handling("socket() error");
    }
    memset(&serv_addr,0,sizeof(serv_addr));
    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=INADDR_ANY;
    serv_addr.sin_port=htons(atoi(argv[1]));

    if(bind(serv_sock,(struct sockaddr*)&serv_addr,sizeof(serv_addr))==INVALID_SOCKET){
        error_handling("bind() error");
    }

    if(listen(serv_sock,5)==INVALID_SOCKET){
        error_handling("listen() error");
    }

    for(int i=0;i<5;i++){
        clnt_addr_size=sizeof(clnt_addr);
        clnt_sock=accept(serv_sock,(struct sockaddr*)&clnt_addr,&clnt_addr_size);
        if(clnt_sock==-1){
            error_handling("accept() error");
        }
        while((str_len=recv(clnt_sock,message,BUF_SIZE,0))!=0){
            send(clnt_sock,message,str_len,0);
        }
        closesocket(clnt_sock);
    }
    closesocket(serv_sock);
    WSACleanup();
    return 0;
}
void error_handling(char *message){
    fputs(message,stderr);
    fputc('\n',stderr);
    exit(1);
}