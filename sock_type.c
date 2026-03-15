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
    SOCKET tcp_sock,udp_sock;
    socklen_t len;
    int state,sock_type;
    tcp_sock=socket(AF_INET,SOCK_STREAM,0);
    udp_sock=socket(AF_INET,SOCK_DGRAM,0);
    printf("SOCK_STREAM: %d \n", SOCK_STREAM);
	printf("SOCK_DGRAM: %d \n", SOCK_DGRAM);
    if(tcp_sock==INVALID_SOCKET){
        error_handling("socket() error");
    }
    if(udp_sock==INVALID_SOCKET){
        error_handling("socket() error");
    }
    len=sizeof(sock_type);
    state=getsockopt(tcp_sock,SOL_SOCKET,SO_TYPE,(char*)&sock_type,&len);
    if(state){
        error_handling("TCP getsockopt() error");
    }
    printf("Socket 1 type: %d\n",sock_type);
    state=getsockopt(udp_sock,SOL_SOCKET,SO_TYPE,(char*)&sock_type,&len);
    if(state){
        error_handling("UDP getsockopt() error");
    }
    printf("Socket 2 type: %d\n",sock_type);
    WSACleanup();
    return 0;
}
void error_handling(char *message){
    fputs(message,stderr);
    fputc('\n',stderr);
    exit(1);
}