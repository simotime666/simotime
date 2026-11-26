#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

char* map_file(const char* file, int* psize)
{
	//打开目标文件
	int fd = open(file, O_RDWR);
	if(-1 == fd)
	{
		perror("file open error");
		return NULL;
	}
	//获取文件大小
	int size = lseek(fd, 0, SEEK_END);
	*psize = size;
	//进行文件映射
	char* ptr = NULL;
	ptr = mmap(NULL, size, PROT_READ|PROT_WRITE, MAP_PRIVATE, fd, 0);
	//关闭文件
	close(fd);
	//返回ptr
	return ptr;
}


int main()
{
	//映射
	int psize;
	char* ptr = map_file("url.txt", &psize);
	if(ptr == NULL)
	{
		printf("open file error");
		return -1;
	}

	//首地址备份
	char* copy_ptr = ptr;
	
	//正则类型的生成
	regex_t preg;
	
	//正则表达式
	char* regex_str = "<a[^>]\\+\\?href=\"\\([^\"]\\+\\?\\)\"[^>]*\\?>\\([^<]*\\?\\)</a>";
	size_t nmatch = 3;
	regmatch_t pmatch[nmatch];//结构体数组

	int err = regcomp(&preg, regex_str, 0);
	if(0 != err)
	{
		printf("regcomp error\n");
		return -1;
	}

	//新建一个result.txt，将结果写入
	FILE* fd = fopen("result.txt", "w");
	if(fd == NULL)
	{
		perror("fopen error");
		return -1;
	}

	while(0 == regexec(&preg, ptr, nmatch, pmatch, 0))
	{
		fprintf(fd, "%.*s\n", pmatch[1].rm_eo - pmatch[1].rm_so, ptr + pmatch[1].rm_so);
		fprintf(fd, "%.*s\n\n", pmatch[2].rm_eo - pmatch[2].rm_so, ptr + pmatch[2].rm_so);
		//ptr需要偏移
		ptr += pmatch[0].rm_eo;
	}
	
	//关闭文件
	fclose(fd);
	
	//释放映射
	munmap(copy_ptr, psize);

	return 0;
}
