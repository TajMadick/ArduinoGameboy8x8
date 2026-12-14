#pragma once

#include <Arduino.h>
#include "Debug.h"
#include "Types.h"

class Task;

struct Interfaces {
  Task* (*addTask)(
    byte parentId, 
    NewTaskParameters params
  );
  Task* (*addRootTask)(
    NewTaskParameters params
  );
  bool (*deleteTask)(
    byte id
  );
  void (*changeProgram)(
    PROGRAM newProgram, int difficulty
  );
};

class TaskInterface 
{
private:
  Interfaces interfaces;
  byte ID_OfThisTask;

public:
  TaskInterface(
    byte id, 
    Interfaces interfaces
  );
  
  Task* addChild(NewTaskParameters params);
  Task* addRootTask(NewTaskParameters params);
  void changeProgram(PROGRAM newProgram, int difficulty = 1);
  void deleteSelf();
  void deleteTask(byte id);
};