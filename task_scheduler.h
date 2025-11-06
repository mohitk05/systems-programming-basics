#ifndef TASK_SCHEDULER_H
#define TASK_SCHEDULER_H

#include <queue>
#include <thread>
#include <vector>
#include <mutex>
#include <condition_variable>

class Job
{
private:
  void (*fn)();
  int priority;
  std::string name;

public:
  Job(std::string name, void (*_fn)());
  Job(void (*_fn)());
  void execute();
  int getPriority();
};

class PriorityComparator
{
public:
  bool operator()(Job *a, Job *b)
  {
    return a->getPriority() > b->getPriority();
  }
};

class Scheduler
{
private:
  std::queue<Job *> queue;
  std::priority_queue<Job *, std::vector<Job *>, PriorityComparator> priority_queue;
  std::vector<std::thread> workers;
  std::mutex queueMutex;
  std::condition_variable cv;

  void doWork();
  bool priorityComparator();

public:
  Scheduler(int nThreads);
  void schedule(Job *job, int priority); // greater means has more priority
  void schedule(Job *job);
  void waitUntilAllDone();
};

#endif // TASK_SCHEDULER_H