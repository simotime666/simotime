#include <PROCESS_COPY.h>

int Process_wait(void)
{
	pid_t zpid;
	int seconds = 0;
	while((zpid = waitpid(-1, NULL, WNOHANG)) >= 0)
	{
		if(zpid > 0)
		{
			//最好把回收了哪些子进程打印出来
			printf("子进程 pid %d成功被回收\n", zpid);
		}
		else if(zpid == 0) 
		{
			printf("父进程pid %d 进入回收子进程状态...\n", getpid());
			sleep(1);
		}
		else
		{
			printf("wait error\n");
			return -1;
		}
	}

	return 0;
}
