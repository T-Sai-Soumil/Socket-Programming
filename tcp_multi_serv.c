#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib,"ws2_32.lib")
#define BUF_SIZE 30

void main(int argc,char *argv[]){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);

    if(argc!=2){
        printf("Usage: %s <port> \n",argv[0]);
        exit(1);
    }

    SOCKET serv_sock,clnt_sock;
    struct sockaddr_in serv_addr,clnt_addr;
    socklen_t clnt_addr_size;
    char message[BUF_SIZE];
    pid_t pid;
    int str_len;

    serv_sock=socket(AF_INET,SOCK_STREAM,0);
    if(serv_sock==INVALID_SOCKET){
        error_handling("socket() error");
    }
    memset(&serv_addr,0,sizeof(serv_addr));
    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=INADDR_ANY;
    serv_addr.sin_port=htons(atoi(argv[1]));

    if(bind(serv_sock,(struct sockaddr*)&serv_addr,sizeof(serv_addr))==SOCKET_ERROR){
        error_handling("bind() error");
    }

    if(listen(serv_sock,5)==SOCKET_ERROR){
        error_handling("listen() error");
    }

    while(1){
        clnt_addr_size=sizeof(clnt_addr);
        clnt_sock=accept(serv_sock,(struct sockaddr*)&clnt_addr,&clnt_addr_size);
        if(clnt_sock==-1){
            continue;
        }
        else{
            puts("new client connected...");
        }
        pid=fork();
        if(pid==-1){
            closesocket(clnt_sock);
            continue;
        }
        if(pid==0){
            closesocket(serv_sock);
            while((str_len=recv(clnt_sock,message,BUF_SIZE,0))!=0){
                send(clnt_sock,message,str_len,0);
            }
            closesocket(clnt_sock);
            puts("client disconnected...");
            return 0;
        }
        else{
            closesocket(serv_sock);
        }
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