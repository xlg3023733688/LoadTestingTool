#include "log.h"

//变量
const char* path = "./log.txt";
int log_fd = openLog(path);

//函数
int openLog(const char* path)
{//打开日志文件描述符
    int fd = open(path,O_CREAT|O_WRONLY|O_APPEND,0644);
    if(fd==-1)
    {//打开/创建日志失败
        perror("open");
        exit(-1);
    }
    return fd;
}

struct tm* getTime()
{//获取当前时间
    time_t now = time(nullptr);
    struct tm* t = localtime(&now);
    return t;
}

void writeLog(const char* level, const char* message)
{
    struct tm* t = getTime();
    dprintf(log_fd, "[%04d-%02d-%02d %02d:%02d:%02d][%s] %s\n",
        t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, 
        t->tm_hour, t->tm_min, t->tm_sec, 
        level, message);
}

void closeLog()
{//关闭日志文件描述符
    int close_stat = close(log_fd);
    if(close_stat==-1)
    {
        perror("close");
        exit(-1);
    }
}