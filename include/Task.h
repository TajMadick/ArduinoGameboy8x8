#pragma once

#include <Arduino.h>
#include "Types.h"
#include "TaskInterface.h"

#define MAX_CHILDREN_TASKS 3

class Task {
public:
  Task() = default;
  Task(byte id, NewTaskParameters params);
  ~Task();

  void addChild(Task* child);
  void clearChildren();

  void deactiveTask();
  void initializeTask(byte id, NewTaskParameters params);

  unsigned long nextTaskTime = 0;
  int interval = 0;
  byte id = 0;

  // gibt nächstes intervall zurück
  int (*callback)(TaskInterface& ctx, void* object) = nullptr;
  void* object;

  bool isActive = false;
  bool oneTime = false;

protected:
  Task* children[MAX_CHILDREN_TASKS];
};
