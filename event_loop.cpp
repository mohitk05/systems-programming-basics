#include "event_loop.hpp"
#include "time.h"

Task::Task(std::string name, std::function<void()> (*_fn)(int))
{
  name = name;
  fn = _fn;
}

std::function<void()> Task::execute(int kq)
{
  return fn(kq);
}

EventLoop::EventLoop()
{
  kq = kqueue();
  loopThread = std::thread(&EventLoop::goAroundTheLoop, this);
}

void EventLoop::schedule(Task *task)
{
  std::lock_guard<std::mutex> lock(queueMutex);
  queue.push(task);
}

void EventLoop::goAroundTheLoop()
{
  std::function<void()> callback;
  while (1)
  {
    // std::cout << "Going around the loop" << std::endl;
    {
      std::lock_guard<std::mutex> lock(queueMutex);
      if (queue.size() > 0)
      {
        Task *task = queue.front();
        queue.pop();
        callback = task->execute(kq);
      }
    }

    struct kevent tevent;
    struct timespec ts;
    ts.tv_sec = 0;
    ts.tv_nsec = 1e7;
    int ret = kevent(kq, NULL, 0, &tevent, 1, &ts);
    if (ret > 0)
    {
      std::cout << "Event: written to file" << std::endl;
      callback();
    }
  }
}

void EventLoop::wait()
{
  loopThread.join();
}