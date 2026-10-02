#pragma once

#include <Arduino.h>
#include "Types.h"

class Task;

class TaskInterface 
{
private:
  Task* (*_addChild)(
    byte parentId, 
    NewTaskParameters params
  );
  void (*_deleteTask)(
    byte id
  );

  byte ID_OfThisTask;

public:
  TaskInterface(
    byte id, 
    Task* (*addChild)(
      byte parentId, 
      NewTaskParameters params
    ),
    void (*deleteTask)(
      byte id
    )
  );
  
  Task* addChild(NewTaskParameters params);
  void deleteSelf();
  void deleteTask(byte id);
};