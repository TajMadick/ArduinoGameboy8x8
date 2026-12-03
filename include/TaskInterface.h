#pragma once

#include <Arduino.h>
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
  void (*deleteTask)(
    byte id
  );
};

class TaskInterface 
{
private:
  Interfaces interfaces;
  byte ID_OfThisTask;
  void (*changeProgramInterface)(PROGRAM newProgram);

public:
  TaskInterface(
    byte id, 
    Interfaces interfaces,
    void (*changeProgram)(PROGRAM newProgram)
  );
  
  Task* addChild(NewTaskParameters params);
  Task* addRootTask(NewTaskParameters params);
  void changeProgram(PROGRAM newProgram);
  void deleteSelf();
  void deleteTask(byte id);
};