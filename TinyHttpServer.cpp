#include "TinyHttpServer.h"
#include "./ThreadPool/ThreadPool.h"

// 函数定义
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

int init()
{ // 初始化
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1)
    {
        writeLog(E, "socket错误");
        exit(-1);
    }
    setNonBlock(listen_fd);
    // 初始化服务器信息
    sockaddr_in server;
    socklen_t server_byte = sizeof(server);
    memset(&server, 0, server_byte);
    server.sin_port = htons(8080);
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    // 绑定端口
    int bind_id = bind(listen_fd, (sockaddr *)&server, server_byte);
    if (bind_id == -1)
    {
        writeLog(E, "bind错误");
        exit(-1);
    }
    return listen_fd;
}

void setNonBlock(int fd)
{
    int old_fd = fcntl(fd, F_GETFL);
    if (old_fd == -1)
    {
        writeLog(W, "fcntl错误");
        return;
    }
    fcntl(fd, F_SETFL, old_fd | O_NONBLOCK);
}

void startService(int listen_fd)
{
    ThreadPoll tp;
    std::string response = readHttp();
    int listen_id = listen(listen_fd, 5);
    if (listen_id == -1)
    {
        writeLog(E, "listen错误");
        exit(-1);
    }
    int epoll_fd = epoll_create1(0);
    struct epoll_event ev, evs[1024];
    ev.data.fd = listen_fd;
    ev.events = EPOLLIN;
    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, listen_fd, &ev);
    std::cout << "服务器正在运行" << std::endl;
    usleep(5000);
    while (1)
    {
        int nfds = epoll_wait(epoll_fd, evs, 1024, -1);
        for (int i = 0; i < nfds; i++)
        {
            if (evs[i].data.fd == listen_fd) // 新监听
            {
                int accept_id = accept(evs[i].data.fd, nullptr, nullptr);
                if (accept_id == -1)
                {
                    writeLog(W, "accept错误");
                    continue;
                }
                std::cout << "有新链接" << std::endl;
                epoll_event new_ev;
                new_ev.data.fd = accept_id;
                new_ev.events = EPOLLIN;
                epoll_ctl(epoll_fd, EPOLL_CTL_ADD, accept_id, &new_ev);
            }
            else
            { // 读写
                // 线程池处理
                int client_fd = evs[i].data.fd;
                epoll_ctl(epoll_fd, EPOLL_CTL_DEL, client_fd, nullptr);
                tp.enqueue([client_fd, response](){
                    char buf[1024];
                    int read_byte = read(client_fd, buf, 1023);
                    if (read_byte > 0) 
                    {
                        buf[read_byte] = '\0';
                        std::cout<<buf<<std::endl;
                        write(client_fd, response.c_str(), response.size());
                    }
                    close(client_fd); });
            }
        }
    }
}