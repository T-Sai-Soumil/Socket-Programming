#include <stdlib.h>
#include <stdio.h>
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
    int snd_buf=1024*3,rcv_buf=1024,state;
    socklen_t len;
    sock=socket(AF_INET,SOCK_STREAM,0);
    if(sock==INVALID_SOCKET){
        error_handling("socket() error");
    }
    state=setsockopt(sock,SOL_SOCKET,SO_SNDBUF,(char*)&snd_buf,sizeof(snd_buf));
    if(state){
        error_handling("SND setsockopt() error");
    }
    len=sizeof(snd_buf);
    state=getsockopt(sock,SOL_SOCKET,SO_SNDBUF,(char*)&snd_buf,&len);
    if(state){
        error_handling("SND getsockopt() error");
    }
    state=setsockopt(sock,SOL_SOCKET,SO_RCVBUF,(char*)&rcv_buf,sizeof(rcv_buf));
    if(state){
        error_handling("RCV setsockopt() error");
    }
    len=sizeof(rcv_buf);
    state=getsockopt(sock,SOL_SOCKET,SO_RCVBUF,(char*)&rcv_buf,&len);
    if(state){
        error_handling("RCV getsockopt() error");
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