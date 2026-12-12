#include "Task.h"

Task::~Task()
{
  killTask();
}

void Task::killTask()
{
  activeTask = false;
  clearChildren();
}

void Task::initializeTask(byte id, NewTaskParameters params)
{
  this->id = id;
  this->interval = params.interval;
  this->callback = params.callback;
  this->object = params.object;
  this->oneTime = params.oneTime;
  this->nextTaskTime = millis() + params.interval;
  activeTask = true;
}

void Task::addChild(Task* child)
{
  // --- Debug ---
  Serial.print("added Child ");
  Serial.print(child->id);
  Serial.print(" to Task ");
  Serial.println(id);
  // -------------

  for (int i = 0; i < MAX_TASK_CHILDREN_TASKS; i++)
  {
    if (children[i] == nullptr) 
    {
      children[i] = child;
    }
  }
}

void Task::clearChildren()
{
  // --- Debug ---
  Serial.print("Clear Children from Task: ");
  Serial.print(this->id);
  Serial.print(" His Children: ");
  for (int i = 0; i < MAX_TASK_CHILDREN_TASKS; i++) 
  {
    Serial.print(this->children[i]->id);
    Serial.print(" : ");
    Serial.print(this->children[i]->activeTask);
    Serial.print(", ");
  }
  Serial.println("");
  // -------------

  for (int i = 0; i < MAX_TASK_CHILDREN_TASKS; i++) 
  {
    if (children[i] != nullptr) 
    {
      children[i]->killTask();
      children[i] = nullptr;
    }
  }
}