#include "../common.h"

class ThreadPoll
{
public:
    ThreadPoll() : stop(false)
    {
        for(int i = 0; i < 10; i++)
        {
            workers.emplace_back(&ThreadPoll::handle, this);
        }
    }

    ~ThreadPoll()
    {
        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            stop = true;
        }
        cv.notify_all(); 
        for(std::thread& worker : workers)
        {
            if(worker.joinable()) {
                worker.join();
            }
        }
    }

    void handle()
    {
        while(1)
        {
            std::function<void()> t;
            { 
                std::unique_lock<std::mutex> lock(queue_mutex);
                cv.wait(lock, [this]{
                    return stop || !taskRun.empty();
                });
                if(stop && taskRun.empty()) {
                    return; 
                }

                t = taskRun.front();
                taskRun.pop();
            }
            t();
        }
    }

    void enqueue(std::function<void()> f)
    {
        {
            std::lock_guard<std::mutex> lock(queue_mutex);
            taskRun.push(f);
        }
        cv.notify_one(); 
    }

private:
    std::mutex queue_mutex;
    std::condition_variable cv;
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> taskRun;
    bool stop; 
};