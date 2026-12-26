#include "TaskGroup.h"

TaskGroup::TaskGroup(Interfaces taskInterfaces, TG_TPYE type): 
  type(type), taskInterfaces(taskInterfaces)
{}

void TaskGroup::killTaskGroup()
{
  clearChildren();
}

Task* TaskGroup::addChild(NewTaskParameters params)
{
  for (int i = 0; i < MAX_TASK_CHILDREN_TASKS; i++)
  {
    // WICHTIG auch checken ob Task überhaubt noch active
    // wenn Task deleted wird oder oneTimeTask kann sonst overflow
    if (children[i] == nullptr || !children[i]->activeTask) 
    {
      Task* child = taskInterfaces.addRootTask(params);
      children[i] = child;

      // --- Debug ---
      DEBUG_PRINT("added Child ");
      DEBUG_PRINT(child->id);
      DEBUG_PRINT(" with callback ");
      DEBUG_PRINT(reinterpret_cast<uintptr_t>(child->callback), HEX);
      DEBUG_PRINT(" to TaskGroup ");
      printTaskGroupType();
      DEBUG_PRINTLN();
      // -------------

      return child;
    }
  }

  ERROR_PRINT("TaskGroup ");
  printTaskGroupType();
  ERROR_PRINTLN(" is full");
  ERROR_PRINTLN("-----------");
  for (int i = 0; i < MAX_TASK_CHILDREN_TASKS; i++)
  {
    ERROR_PRINT(reinterpret_cast<uintptr_t>(children[i]), HEX);
    ERROR_PRINT(" ");
    ERROR_PRINT(children[i]->id);
    ERROR_PRINT(" ");
    ERROR_PRINTLN(reinterpret_cast<uintptr_t>(children[i]->callback), HEX);
  }
  ERROR_PRINTLN("-----------");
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

// nimmt keiner her kann man eig löschen tbh
void TaskGroup::deleteChild(byte id)
{
  if (!taskInterfaces.deleteTask(id))
  {
    ERROR_PRINTLN("Task wurde nicht aus globaler Taskliste gelöscht.");
  }

  for (int i = 0; i < MAX_TASK_CHILDREN_TASKS; i++)
  {
    if (children[i]->id == id)
    {
      children[i] = nullptr;
      return;
    }
  }

  ERROR_PRINT("Task wurde nicht aus TaskGroup ");
  printTaskGroupType();
  ERROR_PRINTLN(" gelöscht");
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