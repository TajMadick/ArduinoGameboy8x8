#pragma once

#include <Arduino.h>
#include "Debug.h"
#include "Types.h"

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