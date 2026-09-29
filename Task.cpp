#include "Task.h"

Task::Task(unsigned long interval, int (*callback)(TaskInterface ctx))
{
  initializeTask(interval, callback);
}

Task::~Task()
{
  deactiveTask();
}

void Task::deactiveTask()
{
  isActive = false;
  clearChildren();
}

void Task::initializeTask(unsigned long interval, int (*callback)(TaskInterface ctx))
{
  this->interval = interval;
  this->callback = callback;
  isActive = true;
}

void Task::addChild(Task* child)
{
  for (int i = 0; i < MAX_CHILDREN_TASKS; i++)
  {
    if (!children[i]->isActive) children[i] = child;
  }
}

void Task::clearChildren()
{
  for (int i = 0; i < MAX_CHILDREN_TASKS; i++) 
  {
    if (children[i]->isActive) 
    {
      children[i]->clearChildren();
      children[i]->isActive = false;
    }
  }
}