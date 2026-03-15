#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <signal.h>
#include <sys/wait.h>

#define BUF_SIZE 30

void read_childproc(int sig);
void error_handling(char *message);

int main(int argc,char *argv[]){

    if(argc!=2){
        printf("Usage: %s <port>\n",argv[0]);
        exit(1);
    }

    struct sigaction sa;
    int state;
    sa.sa_handler=read_childproc;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags=0;
    state=sigaction(SIGCHLD,&sa,0);

    int serv_sock,clnt_sock;
    struct sockaddr_in serv_addr,clnt_addr;
    socklen_t clnt_addr_size;
    char buf[BUF_SIZE];
    pid_t pd;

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
  
    int fds[2];
    pipe(fds);
    pd=fork();
    if(pd==0){
        close(fds[1]);
        FILE *fp=fopen("echo1.txt","wt");
        char message[BUF_SIZE];
        int str_len;
        while((str_len=read(fds[0],message,BUF_SIZE))>0){
            fwrite((void*)message,1,str_len,fp);
        }
        fclose(fp);
        close(fds[0]);
        return 0;
    }
    
    close(fds[0]);
    clnt_addr_size=sizeof(clnt_addr);
    clnt_sock=accept(serv_sock,(struct sockaddr*)&clnt_addr,&clnt_addr_size);
    if(clnt_sock==-1){
        error_handling("accept() error");
    }
    int str_len;
    while((str_len=read(clnt_sock,buf,BUF_SIZE))!=0){
        write(clnt_sock,buf,str_len);
        write(fds[1],buf,str_len);
    }
    close(fds[1]);
    close(clnt_sock);
    close(serv_sock);
    wait(NULL);
    return 0;
}
void read_childproc(int sig){
    pid_t pd;
    int status;
    pd=waitpid(-1,&status,WNOHANG);
    printf("removed proc id: %d \n", pd);
}
void error_handling(char *message)
{
	fputs(message, stderr);
	fputc('\n', stderr);
	exit(1);
}