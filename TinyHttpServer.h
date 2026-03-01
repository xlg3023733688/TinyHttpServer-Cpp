#include "common.h"
#include "./Http/HttpRequest.h"
#include "./Http/HttpResponse.h"

//函数声明
void logo();
int init();
void setNonBlock(int fd);
void startService(int listen_fd);