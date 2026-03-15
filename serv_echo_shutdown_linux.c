#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#define BUF_SIZE 30

void error_handling(char *message);
int main(int argc,char *argv[]){

    if(argc!=2){
        printf("Usage: %s <Port>\n",argv[0]);
        exit(1);
    }

    int serv_sock,clnt_sock;
    struct sockaddr_in serv_addr,clnt_addr;
    socklen_t clnt_addr_size;
    int str_len;
    char message[BUF_SIZE];

    serv_sock=socket(AF_INET,SOCK_STREAM,0);
    if(serv_sock==-1){
        error_handling("socket() error");
    }

    memset(&serv_addr,0,sizeof(serv_addr));
    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=INADDR_ANY;
    serv_addr.sin_port=htons(atoi(argv[1]));

    if(bind(serv_sock,(struct sockaddr*)&serv_addr,sizeof(serv_addr))==-1){
        error_handling("bind() error");
    }

    if(listen(serv_sock,1)==-1){
        error_handling("listen() error");
    }

    clnt_addr_size=sizeof(clnt_addr);
    clnt_sock=accept(serv_sock,(struct sockaddr*)&clnt_addr,&clnt_addr_size);
    if(clnt_sock==-1){
        error_handling("accept() error");
    }

    str_len=read(clnt_sock,message,BUF_SIZE);
    write(clnt_sock,message,str_len);
    printf("No more sending , only reading\n");
    shutdown(clnt_sock,SHUT_WR);
    str_len=read(clnt_sock,message,BUF_SIZE);
    message[str_len]='\0';
    printf("Final Message: %s\n",message);
    close(clnt_sock);
    close(serv_sock);
    return 0;
}
void error_handling(char *message){
    fputs(message,stderr);
    fputc('\n',stderr);
    exit(1);
}