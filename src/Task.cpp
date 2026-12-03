#include "Task.h"

Task::Task(byte id, NewTaskParameters params)
{
  initializeTask(id, params);
}

Task::~Task()
{
  deactiveTask();
}

void Task::deactiveTask()
{
  runInIntervals = false;
  clearChildren();
}

void Task::initializeTask(byte id)
{
  this->id = id;
  runInIntervals = false;
}

void Task::initializeTask(byte id, NewTaskParameters params)
{
  this->id = id;
  this->interval = params.interval;
  this->callback = params.callback;
  this->object = params.object;
  this->oneTime = params.oneTime;
  this->nextTaskTime = millis() + params.interval;
  runInIntervals = true;
}

void Task::addChild(Task* child)
{
  for (int i = 0; i < MAX_TASK_CHILDREN_TASKS; i++)
  {
    if (!children[i]->runInIntervals) children[i] = child;
  }
}

void Task::clearChildren()
{
  for (int i = 0; i < MAX_TASK_CHILDREN_TASKS; i++) 
  {
    if (children[i]->runInIntervals) 
    {
      children[i]->clearChildren();
      children[i]->runInIntervals = false;
    }
  }
}