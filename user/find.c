// #include"kernel/types.h"
// #include"kernel/stat.h"
// #include"user/user.h"
// #include"kernel/fs.h"

// void find(char *path,char *target){
//     char buff[512],*p;
//     int fd;
//     struct dirent de;
//     struct stat st;

//     if((fd=open(path,0))<0){
//         fprintf(2,"find: cannot open %s\n",path);
//         return;
//     }

//     if(fstat(fd,&st)<0){
//         fprintf(2,"find: cannot stat %s\n",path);
//         close(fd);
//         return;
//     }

//     switch(st.type){
//         case T_FILE:
//             if(strcmp(path,target)==0){
//                 printf("%s\n",path);
//             }
//             break;
//         case T_DIR:
//             if(strlen(path)+1+DIRSIZ+1>sizeof(buff)){
//                 fprintf(2,"find: path too long\n");
//                 break;
//             }
//             strcpy(buff,path);
//             p=buff+strlen(buff);
//             *p++='/';
//             while(read(fd,&de,sizeof(de))==sizeof(de)){
//                 if(de.inum==0){
//                     continue;
//                 }
//                 memmove(p,de.name,DIRSIZ);
//                 p[DIRSIZ]=0;
//                 if(stat(buff,&st)<0){
//                     printf("find: cannot stat %s\n",buff);
//                     continue;
//                 }
//                 // 
//                 if(strcmp(de.name,".")!=0 && strcmp(de.name,"..")!=0){
//                     find(buff,target);
//                 }
//             }
//             break;
//     }
//     close(fd);
// }


// int main(int argc,char **argv){
//     if(argc<3){
//         exit(0);
//     }
//     // char target[512];
//     // target[0]='/';
//     // strcpy(target+1,argv[2]);
//     // find(argv[1],target);
//      find(argv[1], argv[2]); 
//     exit(0);
// }
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

// 从路径中提取文件名
char* filename_from_path(char *path) {
    char *p = path;
    char *last_slash = 0;
    
    // 找到最后一个 '/'
    while(*p) {
        if(*p == '/')
            last_slash = p;
        p++;
    }
    
    // 如果有 '/'，返回最后一个 '/' 后面的部分
    if(last_slash)
        return last_slash + 1;
    // 否则返回原字符串
    return path;
}

void find(char *path, char *target){
    char buff[512], *p;
    int fd;
    struct dirent de;
    struct stat st;

    if((fd = open(path, 0)) < 0){
        fprintf(2, "find: cannot open %s\n", path);
        return;
    }

    if(fstat(fd, &st) < 0){
        fprintf(2, "find: cannot stat %s\n", path);
        close(fd);
        return;
    }

    switch(st.type){
        case T_FILE:
            // 只比较文件名部分，而不是完整路径
            if(strcmp(filename_from_path(path), target) == 0){
                printf("%s\n", path);
            }
            break;
            
        case T_DIR:
            if(strlen(path) + 1 + DIRSIZ + 1 > sizeof(buff)){
                fprintf(2, "find: path too long\n");
                break;
            }
            
            // 构造新路径：原路径 + '/' + 文件名
            strcpy(buff, path);
            p = buff + strlen(buff);
            *p++ = '/';
            
            while(read(fd, &de, sizeof(de)) == sizeof(de)){
                if(de.inum == 0){
                    continue;
                }
                
                // 复制文件名到路径中
                memmove(p, de.name, DIRSIZ);
                p[DIRSIZ] = 0;  // 确保字符串结束
                
                // 跳过 "." 和 ".." 目录
                if(strcmp(de.name, ".") != 0 && strcmp(de.name, "..") != 0){
                    // 递归查找子目录
                    find(buff, target);
                }
            }
            break;
    }
    close(fd);
}

int main(int argc, char *argv[]){
    if(argc < 3){
        fprintf(2, "Usage: find <path> <filename>\n");
        exit(1);
    }
    
    // 直接传递路径和要查找的文件名
    find(argv[1], argv[2]);
    exit(0);
}