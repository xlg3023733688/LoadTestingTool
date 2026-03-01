#include "LoadTestingTool.h"

// 变量定义
volatile int timerexpired = 0;
int t = 10;//默认10秒,最少5秒,最多1分钟
int p = 5;//默认10个，最少5个,最多30个

// 函数定义
void logInfo(const char *s)
{ // 正常信息
    writeLog(I, s);
}

void logWarn(const char *s)
{ // 警告信息
    writeLog(W, s);
}

void logError(const char *s)
{ // 错误信息
    writeLog(E, s);
    closeLog(); // 关闭文件描述符
    // exit(-1);
}

void logo()
{ // 启动动画
    std::cout << "==============================================================================\n";
    std::cout << "                            Welcome to My Program                             \n";
    std::cout << "       __  __  _        ____   _   _   ____     __      __      __   \n"
                 "       \\ \\/ / | |      / ___| | \\ | | | __ )   / /_    / /_    / /_  \n"
                 "        \\  /  | |     | |  _  |  \\| | |  _ \\  | '_ \\  | '_ \\  | '_ \\ \n"
                 "        /  \\  | |___  | |_| | | |\\  | | |_) | | (_) | | (_) | | (_) |\n"
                 "       /_/\\_\\ |_____|  \\____| |_| \\_| |____/   \\___/   \\___/   \\___/\n";
    std::cout << "==============================================================================\n";
}

void help()
{
    const char *top1 = "====================================帮助菜单==================================";
    const char *top2 = "| -c  创建子进程个数(最多100个)                                              |";
    const char *top3 = "| -t  设置并发时间(最多30秒)                                                 |";
    const char *top4 = "==============================================================================";
    printf("%s\n%s\n%s\n%s\n", top1,top2,top3,top4);
}

void alarmHandle(int sig)
{
    timerexpired = 1; // 过期
}

void alarmInit()
{
    // 定义 sigaction 结构体
    struct sigaction sa;
    // 清空内存，防止垃圾值
    memset(&sa, 0, sizeof(sa));
    // 1. 设置信号处理函数
    sa.sa_handler = alarmHandle;
    // 2. 清空信号屏蔽字
    sigemptyset(&sa.sa_mask);
    // 设置标志位
    sa.sa_flags = 0;
    // 4. 应用配置
    if (sigaction(SIGALRM, &sa, NULL) == -1)
    {
        perror("sigaction error");
        exit(1);
    }
}

std::string getIp(std::string &url)
{
    addrinfo host;
    memset(&host, 0, sizeof(host)); // 初始化
    host.ai_family = AF_INET;
    host.ai_socktype = SOCK_STREAM;
    addrinfo *res;
    int status = getaddrinfo(url.c_str(), nullptr, &host, &res); // 查询dns
    if (status != 0)
    {
        perror("getaddrinfo");
        logError("getaddrinfo获取dns失败");
    }
    // 转换成字符串
    char ip[INET_ADDRSTRLEN];
    // 取第一个ip地址
    sockaddr_in *ipv4 = (sockaddr_in *)res->ai_addr;
    void *addr = &(ipv4->sin_addr);
    // 转换成二进制
    inet_ntop(res->ai_family, addr, ip, sizeof(ip));
    // 清理内存
    freeaddrinfo(res);
    return std::string(ip);
}

int buildConnect(std::string &ip) // 建立连接
{
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1)
        logError("socket错误");
    sockaddr_in server_metadata;          // 服务端信息
    server_metadata.sin_port = htons(80); // 设置端口
    server_metadata.sin_family = AF_INET;
    socklen_t sock_Size = sizeof(sockaddr_in);
    // 设置Ip地址
    inet_aton(ip.c_str(), &server_metadata.sin_addr);
    // 开始连接
    int client_fd = connect(listen_fd, (sockaddr *)&server_metadata, sock_Size);
    if (client_fd == -1)
    {
        logError("connect连接失败");
    }
    return listen_fd;
}

std::string httpRequest(std::string &host)
{
    std::string req =
        "GET / HTTP/1.1\r\n"
        "Host: " +
        host + "\r\n"
               "Connection: close\r\n"
               "\r\n";
    return req;
}

void createChildProcess(int fd[2], std::string &ip, std::string &request)
{
    for (int i = 0; i < p; i++) // p个子进程
    {
        int childProcess = fork(); // 子进程
        if (childProcess == 0)     // 子
        {
            // 关闭读端
            close(fd[0]);
            // 创建相关数据
            int successCount = 0; // 成功次数
            int count = 0;        // 总执行次数
            // 设置闹钟
            alarm(t);
            while (!timerexpired)
            { // 反复执行
                count++;
                // 建立连接
                int client_fd = buildConnect(ip);
                // 开始写
                write(client_fd, request.c_str(), request.size());
                // 开始读
                char response[1024];
                int byte_read = read(client_fd, response, 1023);
                if (byte_read < 0)
                {
                    if (errno == EINTR)
                    {
                        // 被信号中断了，说明时间到了，直接退出循环
                        break;
                    }
                    // 其他错误处理...
                }
                else if (byte_read > 0)
                { // 判断
                    successCount++;
                }
                close(client_fd);
            }
            // 结果写入管道
            std::string result = std::to_string(count) + " " + std::to_string(successCount) + "\n";
            write(fd[1], result.c_str(), result.size());
            close(fd[1]);
            exit(1);
        }
    }
}

void fatherProcess(int fd[2])
{//父进程
    close(fd[1]); // 关闭写端
    int result_count = 0;
    int result_successsCount = 0;
    // 使用 fdopen 将文件描述符转换为文件流，方便读取
    FILE *pipe_stream = fdopen(fd[0], "r"); // 使用流读取更稳定
    int c, s;
    while (fscanf(pipe_stream, "%d %d", &c, &s) == 2)
    {
        result_count += c;
        result_successsCount += s;
    }
    fclose(pipe_stream);
    // 等待所有子进程退出，防止僵尸进程
    for (int i = 0; i < p; i++)
        wait(NULL);
    std::cout<<"总共:"<<p<<"个子进程,运行:"<<t<<"秒"<<std::endl;
    std::cout << "总发送次数:" << result_count << ",总成功次数:" << result_successsCount << std::endl;
    logInfo("程序结束");
}

void getInput(int argc, char **argv)
{//处理输入
    int runTime = -1;//次数
    int process_count = -1;//子进程个数
    int pos = 1;
    while(argv[pos])
    {
        if(strcmp(argv[pos-1],"-p")==0)//匹配成功
        {
            process_count=atoi(argv[pos]);
        }
        if(strcmp(argv[pos-1],"-t")==0)
        {
            runTime=atoi(argv[pos]);
        }
        pos++;
    }
    if(runTime==-1||runTime>60||runTime<5)
    {
        std::cout<<"时间不符合要求,默认成30秒"<<std::endl;
    }
    else t=runTime;
    if(process_count==-1||process_count>30||process_count<5)
    {
        std::cout<<"子进程个数不符合要求,默认成5个"<<std::endl;
    }
    else p=process_count;
}