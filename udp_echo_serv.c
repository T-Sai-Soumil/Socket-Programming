#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib,"ws2_32.lib")
#define BUF_SIZE 1024

void error_handling(char *message);

int main(int argc,char *argv[]){

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);
    SOCKET serv_sock;
    SOCKET clnt_sock;
    int str_len;
    socklen_t clnt_addr_size;
    struct sockaddr_in serv_addr;
    struct sockaddr_in clnt_addr;
    char message[BUF_SIZE];

    if(argc!=2){
        printf("Usage %s <port>\n",argv[0]);
        exit(1);
    }

    serv_sock=socket(AF_INET,SOCK_DGRAM,0);
    if(serv_sock==INVALID_SOCKET){
        error_handling("socket() error");
    }
    memset(&serv_addr,0,sizeof(serv_addr));
    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=htonl(INADDR_ANY);
    serv_addr.sin_port=htons(atoi(argv[1]));

    if(bind(serv_sock,(struct sockaddr*)&serv_addr,sizeof(serv_addr))==INVALID_SOCKET){
        error_handling("bind() error");
    }
   
    while(1){
        clnt_addr_size=sizeof(clnt_addr);
        str_len=recvfrom(serv_sock,message,BUF_SIZE,0,(struct sockaddr*)&clnt_addr,&clnt_addr_size);
        sendto(serv_sock,message,str_len,0,(struct sockaddr*)&clnt_addr,clnt_addr_size);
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