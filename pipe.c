#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/types.h>

#define BUF_SIZE 30

void read_status(){
    int status;
    pid_t ch=waitpid(-1,&status,WNOHANG);
    if(WIFEXITED(status)){
        printf("child process (pid: %d) terminated with status code: %d\n",ch,WEXITSTATUS(status));
    }
}

void handle_child_process(int* fds,int exitcode){
    char c;
    while(read(fds[0],&c,1)>0 && c!='.'){
        printf("%c",c);
    }
    exit(exitcode);
}

int main(int argc,char *argv[]){

    if(argc!=3){
        printf("Usage: %s <port>\n",argv[0]);
        exit(1);
    }

    struct sigaction sa;
    sa.sa_handler=read_status;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags=0;
    sigaction(SIGCHLD,&sa,0);

    int fds1[2];
    pipe(fds1);
    pid_t ch1=fork();
    if(ch1==0){
       handle_child_process(fds1,32);
    }
    else{
        int fds2[2];
        pipe(fds2);
        pid_t ch2=fork();
        if(ch2==0){
           handle_child_process(fds2,12);
        }
        else{
           char *msg="my child 1 process .";
           write(fds1[1],msg,strlen(msg));
           msg="my child 2 process .";
           write(fds2[1],msg,strlen(msg));
           sleep(5);
        }
    }
    return 0;
}