#include "TaskInterface.h"

TaskInterface::TaskInterface(
  byte id, 
  Interfaces interfaces,
  void (*changeProgram)(PROGRAM newProgram)
  ): interfaces(interfaces), ID_OfThisTask(id), 
  changeProgramInterface(changeProgram)
{ }

Task* TaskInterface::addChild(NewTaskParameters params)
{
  return interfaces.addTask(ID_OfThisTask, params);
}

Task* TaskInterface::addRootTask(NewTaskParameters params)
{
  return interfaces.addRootTask(params);
}

void TaskInterface::changeProgram(PROGRAM newProgram)
{
  changeProgramInterface(newProgram);
}

void TaskInterface::deleteSelf()
{
  interfaces.deleteTask(ID_OfThisTask);
}

void TaskInterface::deleteTask(byte id)
{
  interfaces.deleteTask(id);
}
