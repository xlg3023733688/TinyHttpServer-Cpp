#include "HttpResponse.h"

const char* path = "/root/myproject/TinyHttpServer/Html/index.html";
int file = 0;
const char* head = "HTTP/1.1 200 OK\r\n";
const char* body_lenth = "Content-Length: ";

void httpResponseInit()
{//初始化
    file=open(path,O_RDONLY);
    if(file==-1)
    {
        perror("open");
        writeLog(E,"open打开失败!");
        exit(-1);
    }
}

std::string readHttp()
{//读取本地文件
    httpResponseInit();
    char local[1024];
    int read_byte = read(file,local,1023);
    if(read_byte>0) local[read_byte]='\0';
    else 
    {
        perror("read");
        writeLog(E,"read本地文件失败");
        exit(-1);
    }
    //拼接
    std::string response;
    response=head;
    response+=body_lenth;
    response+=std::to_string(read_byte);
    response+="\r\n\r\n";
    response+=local;
    close(file);
    return response;
}

