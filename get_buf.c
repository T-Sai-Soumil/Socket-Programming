#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib,"ws2_32.lib")

void error_handling(char *message);
int main(){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);
    SOCKET sock;
    int snd_buf,rcv_buf,state;
    socklen_t len;
    sock=socket(AF_INET,SOCK_STREAM,0);
    if(sock==INVALID_SOCKET){
        error_handling("socket() error");
    }
    len=sizeof(snd_buf);
    state=getsockopt(sock,SOL_SOCKET,SO_SNDBUF,(char*)&snd_buf,&len);
    if(state){
        error_handling("getsockopt() error");
    }
    len=sizeof(rcv_buf);
    state=getsockopt(sock,SOL_SOCKET,SO_RCVBUF,(char*)&rcv_buf,&len);
    if(state){
        error_handling("getsockopt() error");
    }
    printf("Input Buffer Size: %d\n",snd_buf);
    printf("Output Buffer Size: %d\n",rcv_buf);
    WSACleanup();
    return 0;
}
void error_handling(char *message){
    fputs(message,stderr);
    fputc('\n',stderr);
    exit(1);
}