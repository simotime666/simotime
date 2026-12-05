#include <PROCESS_COPY.h>

//多进程创建模块
int Process_create(const char* srcfile, const char* destfile, int pronum, int blocksize)
{
	//根据pronum创建多个子进程
	pid_t pid;
	int index;
	for(index = 0; index < pronum; ++index)
	{
		pid = fork();
		if(pid == 0) break;
	}
	if(pid > 0)
	{
		//父进程区域，在这里将目标文件创建一下，以防万一目标文件不存在，如果存在，则清空
		umask(0000);
		int fd_dest = open(destfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if(fd_dest < 0)
		{
			printf("create destfile error\n");
			close(fd_dest);
			return -1;
		}
	}
	else if(pid == 0)
	{
		//子进程区域
		//每个子进程需要进行偏移
		int offset = index * blocksize;
		//execl需要的参数是字符串，所以需要将offset和blocksize类型进行转换
		char stroffset[10];
		char strblocksize[10];
		sprintf(stroffset, "%d", offset);
		sprintf(strblocksize, "%d", blocksize);
		//打印一下文件名
		//printf("源文件%s\n", srcfile);
		//printf("目标文件%s\n", destfile);
		
		//利用execl将拷贝程序重载到这里
		execl("../mod/Copy", "./Copy", srcfile, destfile, stroffset, strblocksize, NULL);
		//正常情况子进程不会执行下面代码
		printf("pid %d execl error\n", getpid());
		return -1;
	}
	else
	{
		printf("fork error\n");
		return -1;
	}
	return 0;
}
