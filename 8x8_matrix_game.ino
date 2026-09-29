#include "Music.h"
#include "Task.h"
#include "Snake.h"
#include "Types.h"

#define MAX_TASKS 5

union Program
{
  Snake snake;
};

Task tasks[MAX_TASKS];
Program currentProgram;

void setup() {
  Music music(11);
  addTask(-1, {0, music.PlaySongTaskContinue, false});
  PlaySongTaskInit(0);

  byte id = uniqueId();
  TaskInterface ctx(id, addTask);
  new (&currentProgram.snake) Snake(ctx, id);
}


byte uniqueId()
{
  bool unique;
  for (int i = 0; i < sizeof(byte); i++)
  {
    unique = true;
    for (int j = 0; j < MAX_TASKS; j++)
    {
      if (tasks[j].id == i)
      {
        unique = false;
        break;
      } 
    }
    if (unique) return i;
  }
  return -1;
}

void addTask(byte parentId, NewTaskParameters params)
{
  Task* newTask = nullptr;
  for (int i = 0; i < MAX_TASKS; i++)
  {
    if (!tasks[i].isActive)
    {
      tasks[i].initializeTask(uniqueId(), params);
      newTask = &tasks[i];
      break;
    }
  }

  for (int i = 0; i < MAX_TASKS; i++)
  {
    if (tasks[i].id == parentId)
    {
      tasks[i].addChild(newTask);
    }
  }
}

void loop() {
  for (int i = 0; i < MAX_TASKS; i++)
  {
    if (millis() <= tasks[i].nextTaskTime)
    {
      TaskInterface ctx(tasks[i].id, addTask);
      if (int newInterval = tasks[i].callback(ctx); newInterval != -1)
      {
        tasks[i].interval = newInterval;
      }
      tasks[i].nextTaskTime = tasks[i].nextTaskTime + tasks[i].interval;
    }
  }
}