#include <PROCESS_COPY.h>

//任务量计算模块
int Block_cur(const char* srcfile, int pronum)
{
	int fd = open(srcfile, O_RDONLY);
	if(fd < 0)
	{
		printf("open srcfile error\n");
		return -1;
	}
	//获取文件大小
	int size = lseek(fd, 0, SEEK_END);
	int block_size = size / pronum;
	if(size % pronum != 0)
	{
		//不能整除，需要将block_size + 1处理，这样能将剩余的字节数分给每个进程
		block_size += 1;
	}
	return block_size;
}


