#include <iostream>
#include <thread>
#include "event_loop.hpp"
#include <fcntl.h>
#include <stdio.h>

// Event loop tests

void callbackOne()
{
  std::cout << "Finally, something written to the file!" << std::endl;
}

std::function<void()> readFileWrite(int kq)
{
  struct kevent event;
  struct kevent tevent;

  int ret, fd;

  fd = open("file", O_RDONLY);

  EV_SET(&event, fd, EVFILT_VNODE, EV_ADD | EV_CLEAR, NOTE_WRITE,
         0, NULL);

  ret = kevent(kq, &event, 1, NULL, 0, NULL);
  if (ret == -1)
  {
    std::cerr << "Failed to attach kevent" << std::endl;
    std::exit(1);
  }

  return []
  {
    std::cout << "Finally, something written to the file!" << std::endl;
  };
}

std::function<void()> simpleTask(int kq)
{
  std::cout << "Simple task done" << std::endl;
  return [] {};
}

void runEventLoopTests()
{
  Task task1("fileWrite", &readFileWrite);
  Task task2("simple", &simpleTask);

  EventLoop loop;

  loop.schedule(&task1);
  loop.schedule(&task2);
  loop.schedule(&task2);
  loop.schedule(&task1);
  std::this_thread::sleep_for(std::chrono::seconds(4));
  loop.schedule(&task2);
  loop.schedule(&task2);
  loop.schedule(&task2);

  loop.wait();
}

int main()
{
  runEventLoopTests();
  return 0;
}