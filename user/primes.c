#include"kernel/types.h"
#include"kernel/stat.h"
#include"user/user.h"

void seive(int left_pipe[2]){
    int  prime;
    read(left_pipe[0],&prime,sizeof(prime));
    if(prime==-1){
        exit(0);
    }
    printf("prime %d\n",prime);
    int right_pipe[2];
    pipe(right_pipe);
    if(fork()==0){
        close(right_pipe[1]);
        close(left_pipe[0]);
        seive(right_pipe);
    }else{
        close(right_pipe[0]);
        int buff;
        while(read(left_pipe[0],&buff,sizeof(buff))&&buff!=-1){
            if(buff%prime!=0){
                write(right_pipe[1],&buff,sizeof(buff));
            }
        }
        buff=-1;
        write(right_pipe[1],&buff,sizeof(buff));
        wait(0);
        exit(0);
    }
}


int main(int argc,char **argv){
    int input_pipe[2];
    pipe(input_pipe);

    if(fork()==0){
        close(input_pipe[1]);
        seive(input_pipe);
        exit(0);
    }else{
        close(input_pipe[0]);
        int i;
        for(i=2;i<=35;i++){
            write(input_pipe[1],&i,sizeof(i));
        }
        i=-1;
        write(input_pipe[1],&i,sizeof(i));
    }
    wait(0);
    exit(0);
}
