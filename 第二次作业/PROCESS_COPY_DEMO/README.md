# 说明

> 1. test是测试文件夹，我把source生成的可执行文件PROCESS_COPY复制到test里了
> 2. 代码基本用的相对路径，注意使用场景，在test直接用就行了
> 3. makefile没写，我先研究一下，有点忘了
> 4. 目标文件destfile的创建方式是O_CREAT和O_TRUNC，不创建也能生成，如果有就会先清除内容
