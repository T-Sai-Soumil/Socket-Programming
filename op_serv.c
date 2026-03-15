#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib,"ws2_32.lib")
#define OPSZ 4
#define BUF_SIZE 1024
#define RSLT_SZ 4


void error_handling(char *message);
int calculation(int opno,int opinfo[],char op);
int main(int argc,char *argv[]){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);

    if(argc!=2){
        printf("Usage: %s <port>\n",argv[0]);
        exit(1);
    }

    SOCKET serv_sock;
    SOCKET clnt_sock;
    struct sockaddr_in serv_addr;
    struct sockaddr_in clnt_addr;
    socklen_t clnt_addr_size;
    char opinfo[BUF_SIZE];int opno;
    int result;int recv_len=0;int recv_cnt=0;
    char message[2];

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

    for(int i=0;i<5;i++){
        if(clnt_sock==INVALID_SOCKET){
            error_handling("accept() error");
        }
        recv(clnt_sock,(char*)&opno,1,0);
        while(opno*OPSZ+1>recv_cnt){
            recv_len=recv(clnt_sock,&opinfo[recv_cnt],1,0);
            recv_cnt+=recv_len;
        }
        //printf("%c\n",opinfo[recv_cnt-1]);
        //printf("size of array send by client: %d",sizeof(opinfo)/sizeof(opinfo[0]));
        result=calculation(opno,(int*)opinfo,opinfo[recv_cnt-1]);
        //printf("%d\n",result);
        send(clnt_sock,(char*)&result,RSLT_SZ,0);
        recv_cnt=0;recv_len=0;
        memset(&opinfo,0,sizeof(opinfo));
    }
    closesocket(clnt_sock);
    closesocket(serv_sock);
    WSACleanup();
    return 0;
}
int calculation(int opno,int opinfo[],char op){
    int result=opinfo[0];
    printf("opinfo[0]: %d\n",opinfo[0]);
    printf("opinfo[1]: %d\n",opinfo[1]);
    printf("opinfo[2]: %d\n",opinfo[2]);
    //printf("%c\n",op);
    //printf("%d\n",result);
    switch(op){
        case '+':
           for(int i=1;i<opno;i++){
            result=result+opinfo[i];
           }
           break;
        case '-':
           for(int i=1;i<opno;i++){
            result=result-opinfo[i];
           }   
           break;
        case '*':
           for(int i=1;i<opno;i++){
            result=result*opinfo[i];
           }   
           break;
        case '/':
           for(int i=1;i<opno;i++){
            result=result/opinfo[i];
           }   
           break;
        default:
           printf("Inavlid operation\n");
           break;   
    }
    return result; 
}
void error_handling(char *message){
    fputs(message,stderr);
    fputc('\n',stderr);
    exit(1);
}