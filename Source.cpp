#include "LoadTestingTool.h"

int main(int argc, char **argv)
{
    alarmInit(); //信号初始化
    logInfo("程序启动");
    logo();
    if (argc <= 1)
    {
        help();
        return 0;
    }
    //读取输入参数
    getInput(argc,argv);
    //输入
    std::string web;
    std::cout << "请输入要测试的网站:";
    std::cin >> web;
    //创建管道
    int fd[2] = {0};
    if (pipe(fd) == -1)
        logError("pipe创建失败");
    //获得Ip
    std::string ip = getIp(web);
    //建立http请求报文
    std::string request = httpRequest(ip);
    //创建子进程
    createChildProcess(fd,ip,request);
    //父进程
    fatherProcess(fd);
    logInfo("程序结束");
    return 0;
}
