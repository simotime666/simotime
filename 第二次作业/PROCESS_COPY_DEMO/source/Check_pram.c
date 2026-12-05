#include <PROCESS_COPY.h>


//参数校验模块
int Check_pram(const char* srcfile, int argc, int pronum)
{
	//验证srcfile是否真实有效
	if(access(srcfile, F_OK) == -1)
	{
		printf("srcfile error\n");
		return -1;
	}

	//验证参数数量不能小于3
	if(argc < 3)
	{
		printf("argc error\n");
		return -1;
	}

	//进程数量限制，不能大于100，不能小于1
	if(pronum < 1 || pronum > 100)
	{
		printf("pronum error\n");
		return -1;
	}
	return 0;
}
