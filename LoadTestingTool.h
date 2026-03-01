#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string>
#include <arpa/inet.h>
#include <netdb.h>
#include <cstring>
#include <sys/types.h>
#include <sstream>
#include <signal.h>
#include <sys/wait.h>
#include "log.h"

//变量声明
extern volatile int timerexpired;//闹钟时间
extern int t;//并发时间
extern int p;//子进程个数

//函数声明
void logInfo(const char* s);//正常信息
void logWarn(const char* s);//警告信息
void logError(const char* s);//错误信息
void logo();//开始logo
void help();//帮助菜单
void alarmHandle(int sig);//闹钟处理函数
void alarmInit();//闹钟初始化
std::string getIp(std::string& url);//转化ip
int buildConnect(std::string& ip);//建立连接
std::string httpRequest(std::string& ip);//http请求
void createChildProcess(int fd[2],std::string& ip,std::string& request);//创建子进程
void fatherProcess(int fd[2]);//父进程
void getInput(int argc, char **argv);