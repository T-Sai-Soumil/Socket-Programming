#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string.h>
#pragma comment(lib,"ws2_32.lib")
#define BUF_SIZE 1024

void error_handling(char *message);
int main(int argc,char *argv[]){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);
    SOCKET clnt_sock;
    struct sockaddr_in serv_addr;
    char message[BUF_SIZE];
    int str_len;
    socklen_t serv_addr_size;

    if(argc!=3){
        printf("Usage: %s <IP><Port>\n",argv[0]);
        exit(1);
    }

    clnt_sock=socket(AF_INET,SOCK_DGRAM,0);
    if(clnt_sock==-1){
        error_handling("socket() error");
    }
    memset(&serv_addr,0,sizeof(serv_addr));
    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=inet_addr(argv[1]);
    serv_addr.sin_port=htons(atoi(argv[2]));

    while(1){
        fputs("Enter 'Q' or 'q' to quit",stderr);
        fputc('\n',stderr);
        fgets(message,BUF_SIZE,stdin);
        if(!strcmp(message,"Q\n") || !strcmp(message,"q\n")){
            break;
        }
        sendto(clnt_sock,message,strlen(message),0,(struct sockaddr*)&serv_addr,sizeof(serv_addr));
        serv_addr_size=sizeof(serv_addr);
        str_len=recvfrom(clnt_sock,message,BUF_SIZE,0,(struct sockaddr*)&serv_addr,&serv_addr_size);
        message[str_len]='\0';
        printf("Message: %s",message);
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