main:TinyHttpServer.cpp ./Log/log.cpp source.cpp ./Http/HttpRequest.cpp ./Http/HttpResponse.cpp ./ThreadPool/ThreadPool.cpp
	g++ TinyHttpServer.cpp ./Log/log.cpp source.cpp ./Http/HttpRequest.cpp ./Http/HttpResponse.cpp ./ThreadPool/ThreadPool.cpp -o main
.PHONY:clean
clean:
	rm -f main