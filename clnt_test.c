#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib,"ws2_32.lib");
#define BUF_SIZE 100

void error_handling(char *message);
int main(int argc,char *argv[]){

    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);

    SOCKET serv_sock;
    int str_len;

    struct sockaddr_in serv_addr;

    char message[BUF_SIZE];
    if(argc!=3){
        printf("Usage %s <port>\n",argv[0]);
        exit(1);
    }
 
    serv_sock=socket(AF_INET,SOCK_STREAM,0);
    if(serv_sock==-1){
        error_hamdling("socket() error");
    }
    memset(&serv_addr,0,sizeof(serv_addr));
    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=inet_addr(argv[1]);
    serv_addr.sin_port=htons(atoi(argv[2]));

    if(connect(serv_sock,(struct sockaddr*)&serv_addr,sizeof(serv_addr))==SOCKET_ERROR){
        error_handling("connect() error");
    }

    str_len=recv(serv_sock,message,sizeof(message)-1,0);
    message[str_len]='\0';
    printf("Message : %s \n",message);
    closesocket(message);
    WSACleanup();
    return 0;
}
void error_handling(char *message){
    fputs(message,stderr);
    fputc('\n',stderr);
    exit(1);
}