#include <PROCESS_COPY.h>

int main(int argc, char** argv)
{
	//检查用户是否限定了进程数量
	if(argc < 3 || argc > 4)
	{
		printf("parameter error\n");
		return -1;
	}
	int pronum = 3;
	if(argc == 4) pronum = atoi(argv[3]);

	//1.先进行参数校验
	if(Check_pram(argv[1], argc, pronum) == -1) return -1;
	else
	{
		printf("1.参数校验没有问题\n");
	}

	//2.再调用任务量计算模块
	int blocksize = Block_cur(argv[1], pronum);
	if(blocksize == -1) return -1;
	else
	{
		printf("2.任务量计算模块没有问题\n");
	}

	//3.之后调用多进程模块
	if(Process_create(argv[1], argv[2], pronum, blocksize) == -1) return -1;

	//4.调用回收模块
	if(Process_wait() == -1) return -1;
	else
	{
		printf("回收模块没有问题\n");
	}

	return 0;
}
