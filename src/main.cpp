#include "MusicPlayer.h"
#include "Task.h"
#include "Snake.h"
#include "Types.h"
#include "Program.h"

#include <Arduino.h>
#include <new>

#define MAX_TASKS 5

Task tasks[MAX_TASKS];
Program currentProgram;

byte uniqueId()
{
  bool unique;
  for (size_t i = 0; i < 256; i++)
  {
    unique = true;
    for (int j = 0; j < MAX_TASKS; j++)
    {
      if (tasks[j].isActive && tasks[j].id == i)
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

void deleteTask(byte id)
{
  (void)id;
  //funktioniert daweil noch nicht
}

void setup() {
  Serial.begin(9600);

  MusicPlayer music(11);
  addTask(-1, {0, music.PlaySongContinueWrapper, &music});
  music.PlaySongInit(2);

  byte id = uniqueId();
  TaskInterface ctx(id, addTask, deleteTask);
  new (&currentProgram.snake) Snake(ctx, id);
}

void loop() {
  for (int i = 0; i < MAX_TASKS; i++)
  {
    if (tasks[i].isActive && millis() >= tasks[i].nextTaskTime)
    {
      //Serial.println(i, HEX);
      TaskInterface ctx(tasks[i].id, addTask, deleteTask);

      int newInterval = tasks[i].callback(ctx, tasks[i].object); 

      if (newInterval != -1)
      {
        tasks[i].interval = newInterval;
      }
      tasks[i].nextTaskTime = tasks[i].nextTaskTime + tasks[i].interval;
    }
  }
}