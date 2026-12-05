#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>

//参数校验模块
int Check_pram(const char* srcfile, int argc, int pronum);
//任务量计算模块
int Block_cur(const char* srcfile, int pronum);
//多进程创建模块
int Process_create(const char* srcfile, const char* destfile, int pronum, int blocksize);
//进程回收模块
int Process_wait(void);
