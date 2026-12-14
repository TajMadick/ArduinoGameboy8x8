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
      Serial.print("added Child ");
      Serial.print(child->id);
      Serial.print(" to TaskGroup ");
      printTaskGroupType();
      Serial.println();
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
    Serial.print("MusicPlayer");
    break;
  case TG_TPYE::SOUNDEFFECTPLAYER:
    Serial.print("SoundEffectPlayer");
    break;
  case TG_TPYE::MENU:
    Serial.print("Menu");
    break;
  case TG_TPYE::SNAKE:
    Serial.print("Snake");
    break;
  default:
    break;
  }
}

void TaskGroup::deleteChild(byte id)
{
  if (!taskInterfaces.deleteTask(id))
  {
    Serial.println("Task wurde nicht aus globaler Taskliste gelöscht.");
  }

  for (int i = 0; i < MAX_TASK_CHILDREN_TASKS; i++)
  {
    if (children[i]->id == id)
    {
      children[i] = nullptr;
      return;
    }
  }

  Serial.println("Task wurde nicht aus TaskGroup Taskliste gelöscht.");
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