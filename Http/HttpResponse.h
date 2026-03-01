//响应处理
#include <iostream>
#include <fcntl.h>
#include <string>
#include "/root/myproject/TinyHttpServer/Log/log.h"

//数据
extern const char* path;
extern int file;
extern const char* head;
extern const char* body_lenth;

//函数声明
void httpResponseInit();//初始化
std::string readHttp();//读取本地文件