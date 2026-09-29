#pragma once

#include <Arduino.h>
#include "Types.h"
#include "TaskInterface.h"

#define MAX_CHILDREN_TASKS 3

class Task {
public:
  Task() = default;
  Task(unsigned long interval, int (*callback)(TaskInterface ctx));
  ~Task();

  void addChild(Task* child);
  void clearChildren();

  void deactiveTask();
  void initializeTask(unsigned long interval, int (*callback)(TaskInterface ctx));

  unsigned long nextTaskTime = 0;
  int interval = 0;
  // gibt nächstes intervall zurück
  int (*callback)(TaskInterface ctx) = nullptr;
  bool isActive = false;
  byte id = 0;
  bool oneTimeTask = false;

protected:
  Task* children[MAX_CHILDREN_TASKS];
};
