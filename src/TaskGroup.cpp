#include "TaskGroup.h"

TaskGroup::TaskGroup(Interfaces taskInterfaces, TG_TPYE type): 
  taskInterfaces(taskInterfaces), type(type)
{}

void TaskGroup::killTaskGroup()
{
  clearChildren();
}

Task* TaskGroup::addChild(NewTaskParameters params)
{
  for (int i = 0; i < MAX_TASK_CHILDREN_TASKS; i++)
  {
    if (children[i] == nullptr) 
    {
      Task* child = taskInterfaces.addRootTask(params);
      children[i] = child;

      // --- Debug ---
      DEBUG_PRINT("added Child ");
      DEBUG_PRINT(child->id);
      DEBUG_PRINT(" to TaskGroup ");
      printTaskGroupType();
      DEBUG_PRINTLN();
      // -------------

      return child;
    }
  }
  return nullptr;
}

void TaskGroup::printTaskGroupType()
{
  switch (type)
  {
  case TG_TPYE::MUSICPLAYER:
    DEBUG_PRINT("MusicPlayer");
    break;
  case TG_TPYE::SOUNDEFFECTPLAYER:
    DEBUG_PRINT("SoundEffectPlayer");
    break;
  case TG_TPYE::MENU:
    DEBUG_PRINT("Menu");
    break;
  case TG_TPYE::SNAKE:
    DEBUG_PRINT("Snake");
    break;
  default:
    break;
  }
}

void TaskGroup::deleteChild(byte id)
{
  if (!taskInterfaces.deleteTask(id))
  {
    DEBUG_PRINTLN("Task wurde nicht aus globaler Taskliste gelöscht.");
  }

  for (int i = 0; i < MAX_TASK_CHILDREN_TASKS; i++)
  {
    if (children[i]->id == id)
    {
      children[i] = nullptr;
      return;
    }
  }

  DEBUG_PRINTLN("Task wurde nicht aus TaskGroup Taskliste gelöscht.");
}

void TaskGroup::clearChildren()
{
  for (int i = 0; i < MAX_TASK_CHILDREN_TASKS; i++) 
  {
    if (children[i] != nullptr) 
    {
      children[i]->killTask();
      children[i] = nullptr;
    }
  }
}