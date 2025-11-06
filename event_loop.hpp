// Event loop
#include <iostream>
#include <queue>
#include <sys/event.h>
#include <thread>

class Task
{
private:
  std::function<void()> (*fn)(int);
  std::string name;

public:
  Task(std::string name, std::function<void()> (*_fn)(int));
  std::function<void()> execute(int kq);
};

class EventLoop
{
private:
  std::queue<Task *> queue;
  int kq;
  std::thread loopThread;
  std::mutex queueMutex;

public:
  EventLoop();
  void schedule(Task *task);
  void goAroundTheLoop();
  void wait();
};