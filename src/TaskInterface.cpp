#include "TaskInterface.h"

TaskInterface::TaskInterface(
  byte id, 
  void (*addChild)(
    byte parentId, 
    NewTaskParameters params
  ),
  void (*deleteTask)(
    byte id
  )
  ): _addChild(addChild), _deleteTask(deleteTask), ID_OfThisTask(id)
{
  
}

void TaskInterface::addChild(NewTaskParameters params)
{
  _addChild(ID_OfThisTask, params);
}

void TaskInterface::deleteSelf()
{
  _deleteTask(ID_OfThisTask);
}