#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib,"ws2_32.lib")
#define BUF_SIZE 30

void error_handling(char *message);
int main(int argc,char *argv[]){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);
    SOCKET serv_sock;
    SOCKET clnt_sock;
    socklen_t clnt_addr_size;
    char message[BUF_SIZE];
    struct sockaddr_in serv_addr;
    struct sockaddr_in clnt_addr;
    FILE *fp;
    int read_cnt;

    if(argc!=2){
        printf("Usage: %s <port>\n",argv[0]);
        exit(1);
    }

    fp=fopen("half_tcp_serv.c","rb");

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

    clnt_addr_size=sizeof(clnt_addr);
    clnt_sock=accept(serv_sock,(struct sockaddr*)&clnt_addr,&clnt_addr_size);
    if(clnt_sock==INVALID_SOCKET){
        error_handling("accept() error");
    }

    while(1){
        read_cnt=fread((void*)message,1,BUF_SIZE,fp);
        if(read_cnt<BUF_SIZE){
            send(clnt_sock,message,read_cnt,0);
            break;
        }
        send(clnt_sock,message,BUF_SIZE,0);
    }
    shutdown(clnt_sock,SD_SEND);
    recv(clnt_sock,message,BUF_SIZE,0);
    printf("Message from client: %s \n",message);
    fclose(fp);
    closesocket(serv_sock);
    closesocket(clnt_sock);
    WSACleanup();
    return 0;
}
void error_handling(char *message){
    fputs(message,stderr);
    fputc('\n',stderr);
    exit(1);
}