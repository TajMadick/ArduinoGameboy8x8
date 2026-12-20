#include "TaskInterface.h"

TaskInterface::TaskInterface(
  byte id, 
  Interfaces interfaces
  ): interfaces(interfaces), ID_OfThisTask(id)
{ }

Task* TaskInterface::addChild(NewTaskParameters params)
{
  return interfaces.addTask(ID_OfThisTask, params);
}

Task* TaskInterface::addRootTask(NewTaskParameters params)
{
  DEBUG_PRINTLN("SOLLTE NUR EINMAL AUFRUFEN");
  return interfaces.addRootTask(params);
}

void TaskInterface::changeProgram(PROGRAM newProgram, int difficulty)
{
  interfaces.changeProgram(newProgram, difficulty);
} 

void TaskInterface::deleteSelf()
{
  interfaces.deleteTask(ID_OfThisTask);
}

void TaskInterface::deleteTask(byte id)
{
  interfaces.deleteTask(id);
}
