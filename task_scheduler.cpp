#include "task_scheduler.h"
#include <iostream>

// Job implementation
Job::Job(void (*_fn)()) : fn(_fn) {}
Job::Job(std::string name, void (*_fn)()) : fn(_fn), name(name) {}

void Job::execute()
{
  std::cout << "Executing thread: " << name << std::endl;
  fn();
}

int Job::getPriority()
{
  return priority;
}

// Scheduler implementation
void Scheduler::doWork()
{
  while (1)
  {
    Job *job;
    int queueEmpty = 1;
    {
      std::unique_lock<std::mutex> lock(queueMutex);
      cv.wait(lock, [this]
              { return priority_queue.size() > 0; });
      const size_t len = priority_queue.size();
      if (len > 0)
      {
        job = priority_queue.top();
        priority_queue.pop();
        queueEmpty = 0;
      }
    }

    if (!queueEmpty)
    {
      job->execute();
    }
  }
}

Scheduler::Scheduler(int nThreads)
{
  for (int i = 0; i < nThreads; i++)
  {
    workers.push_back(std::thread{[this]
                                  {
                                    doWork();
                                  }});
  }
}

void Scheduler::schedule(Job *job, int priority)
{
  {
    std::lock_guard<std::mutex> lock(queueMutex);
    priority_queue.push(job);
  }
  cv.notify_one();
}

void Scheduler::schedule(Job *job)
{
  schedule(job, 0);
}

void Scheduler::waitUntilAllDone()
{
  for (auto &worker : workers)
  {
    worker.join();
  }
}