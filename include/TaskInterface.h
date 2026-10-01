#pragma once

#include <Arduino.h>
#include "Types.h"

class TaskInterface 
{
private:
  void (*_addChild)(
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
    void (*addChild)(
      byte parentId, 
      NewTaskParameters params
    ),
    void (*deleteTask)(
      byte id
    )
  );
  
  void addChild(NewTaskParameters params);
  void deleteSelf();
};