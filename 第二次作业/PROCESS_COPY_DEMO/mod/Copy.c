#include <PROCESS_COPY.h>

//外挂模块，用来拷贝
int main(int argc, char** argv)
{
	//打开源文件srcfile
	int fd_src = open(argv[1], O_RDONLY);
	//printf("Copy.c打开源文件%s\n", argv[1]);
	if(fd_src < 0)
	{
		perror("open srcfile error");
		close(fd_src);
		return -1;
	}
	//打开目标文件destfile
	int fd_dest = open(argv[2], O_WRONLY);
	//printf("Copy.c打开目标文件%s\n", argv[2]);
	if(fd_dest < 0)
	{
		perror("open destfile error");
		close(fd_dest);
		return -1;
	}
	//对两个文件进行偏移
	int offset = atoi(argv[3]);
	lseek(fd_src, offset, SEEK_SET);
	lseek(fd_dest, offset, SEEK_SET);

	//开辟缓冲区，利用read和write实现拷贝
	char tmp[4096];
	int blocksize = atoi(argv[4]);
	while(blocksize > 0)
	{
		int len = blocksize > sizeof(tmp) ? sizeof(tmp) : blocksize;
		int size = read(fd_src, tmp, len);
		if(size <= 0) break;
		write(fd_dest, tmp, size);
		blocksize -= size;
	}
	//关闭文件
	close(fd_src);
	close(fd_dest);

	return 0;
}
