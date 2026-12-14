#pragma once

#include <Arduino.h>
#include "Debug.h"

#include "Types.h"
#include "TaskInterface.h"
#include "Constants.h"

class Task {
public:
  ~Task();

  void initializeTask(byte id, NewTaskParameters params);

  void killTask();
  void addChild(Task* id);
  void clearChildren();

  unsigned long nextTaskTime = 0;
  int interval = 0;
  byte id = 0;

  // gibt nächstes intervall zurück
  int (*callback)(TaskInterface& ctx, void* object) = nullptr;
  void* object;

  bool activeTask = false;
  bool oneTime = false;

protected:
  Task* children[MAX_TASK_CHILDREN_TASKS] = { nullptr };
};
