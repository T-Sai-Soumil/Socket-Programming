#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <sys/time.h>

#define BUF_SIZE 30

void error_handling(char *message);
int main(int argc,char *argv[]){

    if(argc!=3){
        printf("Usage: %s <port>\n",argv[0]);
        exit(1);
    }

    int serv_sock,clnt_sock;
    struct sockaddr_in serv_addr,clnt_addr;
    socklen_t clnt_addr_size;
    char message[BUF_SIZE];

    fd_set reads,cpy_reads;
    int fd_num,fd_max;
    FD_ZERO(&reads);
    

    serv_sock=socket(AF_INET,SOCK_STREAM,0);
    if(serv_sock==-1){
        error_handling("socket() error");
    }

    memset(&serv_addr,0,sizeof(serv_addr));
    serv_addr.sin_family=AF_INET;
    serv_addr.sin_addr.s_addr=INETADDR_ANY;
    serv_addr.sin_port=htons(atoi(argv[1]));

    if(bind(serv_sock,(struct sockaddr*)&serv_addr,sizeof(serv_addr))==-1){
        error_handling("bind() error");
    }

    FD_SET(serv_sock,&reads);
    fd_max=serv_sock;

    if(listen(serv_sock,5)==-1){
        error_handling("listen() error");
    }

    while(1){

        cpy_reads=reads;
        timeout.tv_sec=5;
        timeout.tv_usec=5000;

        if((fd_num=select(fd_max+1,&cpy_reads,0,0,&timeout))==-1){
            break;
        }
   
        if(fd_num==0){
            continue;
        }

        for(int i=0;i<fd_max+1;i++){
            if(FD_ISSET(i,&cpy_reads)){
                if(i==serv_sock){
                    clnt_addr_size=sizeof(clnt_addr);
                    clnt_sock=accept(serv_sock,(struct sockaddr*)&clnt_addr,&clnt_addr_size);
                    if(clnt_sock==-1){
                        error_handling("accept() error");
                    }
                    printf("New client connected\n");
                    FD_SET(clnt_sock,&reads);
                    if(clnt_sock>fd_max){
                        fd_max=clnt_sock;
                    }
                }
                else{
                    int str_len;
                    str_len=read(i,buf,BUF_SIZE);
                    if(str_len==0){
                        FD_CLR(i,&reads);
                        close(i);
                        printf("Client %d closed.\n",i);
                    }
                    else{
                        write(i,message,str_len);
                    }
                }
            }
        }
    }
    close(serv_sock);
    return 0;
}
void error_handling(char *message){
    fputs(message,stderr);
    fputc('\n',stderr);
    exit(1);
}