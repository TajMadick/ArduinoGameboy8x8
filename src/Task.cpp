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
  DEBUG_PRINT("added Child ");
  DEBUG_PRINT(child->id);
  DEBUG_PRINT(" to Task ");
  DEBUG_PRINTLN(id);
  // -------------

  for (int i = 0; i < MAX_TASK_CHILDREN_TASKS; i++)
  {
    // WICHTIG auch checken ob Task überhaubt noch active
    // wenn Task deleted wird oder oneTimeTask kann sonst overflow
    if (children[i] == nullptr || !children[i]->activeTask) 
    {
      children[i] = child;
    }
  }
  
  DEBUG_PRINT("Task ");  
  DEBUG_PRINT(id);  
  DEBUG_PRINTLN(" is full");
  DEBUG_PRINTLN("-----------");
  for (int i = 0; i < MAX_TASK_CHILDREN_TASKS; i++)
  {
    DEBUG_PRINT(reinterpret_cast<uintptr_t>(children[i]), HEX);
    DEBUG_PRINT(" ");
    DEBUG_PRINT(children[i]->id);
    DEBUG_PRINT(" ");
    DEBUG_PRINTLN(reinterpret_cast<uintptr_t>(children[i]->callback), HEX);
  }
  DEBUG_PRINTLN("-----------");
}

void Task::clearChildren()
{
  // --- Debug ---
  DEBUG_PRINT("Clear Children from Task: ");
  DEBUG_PRINT(this->id);
  DEBUG_PRINT(" His Children: ");
  for (int i = 0; i < MAX_TASK_CHILDREN_TASKS; i++) 
  {
    DEBUG_PRINT(this->children[i]->id);
    DEBUG_PRINT(" : ");
    DEBUG_PRINT(this->children[i]->activeTask);
    DEBUG_PRINT(", ");
  }
  DEBUG_PRINTLN("");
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