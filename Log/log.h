#include "../common.h"

//宏
#define I "INFO"  //正常信息
#define W "WARN"  //警告
#define E "ERROR" //错误

//文件描述符
extern const char* log_path;
extern int log_fd;

//函数定义
int openLog(const char* log_path);
struct tm* getTime();
void writeLog(const char* level,const char* message);
void closeLog();