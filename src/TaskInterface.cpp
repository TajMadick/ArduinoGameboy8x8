#include "TaskInterface.h"

TaskInterface::TaskInterface(
  byte id, 
  Task* (*addChild)(
    byte parentId, 
    NewTaskParameters params
  ),
  void (*deleteTask)(
    byte id
  )
  ): _addChild(addChild), _deleteTask(deleteTask), ID_OfThisTask(id)
{
  
}

Task* TaskInterface::addChild(NewTaskParameters params)
{
  return _addChild(ID_OfThisTask, params);
}

void TaskInterface::deleteSelf()
{
  _deleteTask(ID_OfThisTask);
}


void TaskInterface::deleteTask(byte id)
{
  _deleteTask(id);
}