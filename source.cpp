#include "TinyHttpServer.h"


int main()
{
    //信号忽略
    signal(SIGPIPE, SIG_IGN);
    logo();
    startService(init());
    return 0;
}