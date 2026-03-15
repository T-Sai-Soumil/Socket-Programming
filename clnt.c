#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib,"ws2_32.lib")
#define BUF_SIZE 100

void error_handling(char *message);
int main(int argc,char *argv[]){

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sock;
    struct sockaddr_in serv_addr;
    char buf[BUF_SIZE];
    int str_len;

    if(argc != 3){ printf("Usage : %s <IP> <port>\n", argv[0]); exit(1); }

    sock=socket(AF_INET,SOCK_STREAM,0);
    if(sock==INVALID_SOCKET){
        error_handling("socket() error");
    }

    memset(&serv_addr,0,sizeof(serv_addr));
    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=inet_addr(argv[1]);
    serv_addr.sin_port=htons(atoi(argv[2]));

    if(connect(sock,(struct sockaddr*)&serv_addr,sizeof(serv_addr))==SOCKET_ERROR){
        printf("Connect error code: %d\n", WSAGetLastError());
        error_handling("connect() error");
    }
    
    str_len=recv(sock,buf,sizeof(buf)-1,0);
    buf[str_len]='\0';
    printf("Message : %s \n",buf);
    closesocket(sock);
    WSACleanup();
    return 0;
}
void error_handling(char *message){
    fputs(message,stderr);
    fputc('\n',stderr);
    exit(1);
}
