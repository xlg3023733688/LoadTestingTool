#include <iostream>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
#include <time.h>

//宏
#define I "INFO"  //正常信息
#define W "WARN"  //警告
#define E "ERROR" //错误

//文件描述符
extern const char* path;
extern int log_fd;

//函数定义
int openLog(const char* path);
struct tm* getTime();
void writeLog(const char* level,const char* message);
void closeLog();