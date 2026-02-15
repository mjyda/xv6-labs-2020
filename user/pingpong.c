#include"kernel/types.h"
#include"kernel/stat.h"
#include"user/user.h"

int main(int argc,char **argv){
    int pp2c[2],c2pp[2];
    pipe(pp2c);
    pipe(c2pp);
    if(fork()==0){
        write(pp2c[1],".",1);
        close(pp2c[1]);
        char buff;
        read(c2pp[0],&buff,1);
        printf("%d: received pong\n",getpid());
        wait(0);
    }else{
        char buff;
        read(pp2c[0],&buff,1);
        printf("%d: received ping\n",getpid());
        write(c2pp[1],".",1);
        close(c2pp[1]);
        wait(0);
    }
    close(pp2c[0]);
    close(c2pp[0]);
    exit(0);
}