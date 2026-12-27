#pragma once

#include <Arduino.h>
#include "Debug.h"
#include "Constants.h"
#include "Task.h"

enum class TG_TPYE {
  MUSICPLAYER,
  SOUNDEFFECTPLAYER,
  MENU,
  SNAKE,
  PONG,
};

class TaskGroup
{
public:
  TaskGroup(Interfaces taskInterfaces, TG_TPYE type);

  Task* addChild(NewTaskParameters params);
  void deleteChild(byte id);
  void clearChildren();

  TG_TPYE type;

  // Inoffizial destructor -> bei Programm change muss diese Methode aufgerufen werden
  void killTaskGroup();

protected:
  // id's of child Tasks
  Task* children[MAX_TASK_CHILDREN_TASKS] = { nullptr };
  Interfaces taskInterfaces;

private:
  void printTaskGroupType();
};