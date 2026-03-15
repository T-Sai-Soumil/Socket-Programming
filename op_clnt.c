#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib,"ws2_32.lib")
#define OPSZ 4
#define BUF_SIZE 1024
#define RSLT_SZ 4

void error_handling(char *message);
int main(int argc,char *argv[]){
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2),&wsa);
    if(argc!=3){
        printf("Usage: %s <IP><Port>",argv[0]);
        exit(1);
    }
    SOCKET clnt_sock;
    struct sockaddr_in serv_addr;
    char opinfo[BUF_SIZE];
    int opno;int result;char message[10];

    clnt_sock=socket(AF_INET,SOCK_STREAM,0);
    if(clnt_sock==INVALID_SOCKET){
        error_handling("socket() error");
        exit(1);
    }
    memset(&serv_addr,0,sizeof(serv_addr));
    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=inet_addr(argv[1]);
    serv_addr.sin_port=htons(atoi(argv[2]));

    if(connect(clnt_sock,(struct sockaddr*)&serv_addr,sizeof(serv_addr))==INVALID_SOCKET){
        error_handling("connect() error");
    }

    while(1){
        fputs("Enter the number of operands",stdout);
        fputc('\n',stdout);
        scanf("%d",&opno);
        opinfo[0]=(char)opno;
        for(int i=0;i<opno;i++){
            printf("Operand %d: ",i+1);
            scanf("%d",(int*)&opinfo[i*OPSZ+1]);
            fputc('\n',stdout);
        }
        printf("Enter the operator: ");
        scanf(" %c",&opinfo[opno*OPSZ+1]);
        printf("\n");
        send(clnt_sock,opinfo,opno*OPSZ+2,0);
        recv(clnt_sock,(char*)&result,RSLT_SZ,0);
        printf("Result: %d\n",result);
        getchar();
        char choice;

        printf("Enter 'Q' or 'q' to exit, any other key to continue: ");
        scanf("%c",&choice);

        if(choice=='Q' || choice=='q'){
           break;
        }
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