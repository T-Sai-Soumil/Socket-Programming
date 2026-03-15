#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib,"ws2_32.lib")
#define BUF_SIZE 30

void error_handling(char *message);
int main(int argc,char *argv[]){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);
    SOCKET clnt_sock;
    struct sockaddr_in serv_addr;
    char message[BUF_SIZE];
    FILE *fp;
    int read_cnt;
    char *msg1="Thank You\n";

    if(argc!=3){
        printf("Usage: %s <IP><Port>\n",argv[0]);
        exit(1);
    }

    fp=fopen("half_tcp.c","wb");
    clnt_sock=socket(AF_INET,SOCK_STREAM,0);
    if(clnt_sock==INVALID_SOCKET){
        error_handling("socket() error");
    }

    memset(&serv_addr,0,sizeof(serv_addr));
    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=inet_addr(argv[1]);
    serv_addr.sin_port=htons(atoi(argv[2]));

    if(connect(clnt_sock,(struct sockaddr*)&serv_addr,sizeof(serv_addr))==SOCKET_ERROR){
        printf("WSA Error: %d\n", WSAGetLastError());
        error_handling("connect() error");
    }

    while(1){
        if((read_cnt=recv(clnt_sock,message,BUF_SIZE,0))!=0){
            fwrite((void*)message,1,read_cnt,fp);
        }
        else{
            break;
        }
    }
    puts("Received file data");
    send(clnt_sock,msg1,10,0);
    closesocket(clnt_sock);
    WSACleanup();
    return 0;
}
void error_handling(char *message){
    fputs(message,stderr);
    fputc('\n',stderr);
    exit(1);
}