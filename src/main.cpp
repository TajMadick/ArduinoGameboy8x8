#include "MusicPlayer.h"
#include "Task.h"
#include "Snake.h"
#include "Types.h"
#include "Program.h"
#include "Constants.h"
#include "Buzzer.h"
#include "Joystick.h"
#include "Screen.h"

#include <Arduino.h>
#include <new>

Task tasks[MAX_TASKS];
Program currentProgram;
MusicPlayer* music;
Screen screen;
Joystick joystick;
Buzzer buzzer;
IO io = {&screen, &joystick, &buzzer};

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

Task* addTask(byte parentId, NewTaskParameters params)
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
  return newTask;
}

void deleteTask(byte id)
{
  for (int i = 0; i < MAX_TASKS; i++)
  {
    if (tasks[i].id == id)
    {
      tasks[i].isActive = false;
    }
  }
}

void setup() {
  Serial.begin(9600);

  byte musicId = uniqueId();
  TaskInterface ctxMusic(musicId, addTask, deleteTask); 
  // static damit Objekt nicht nach setup zerstört wird
  static MusicPlayer musicObject(ctxMusic, musicId, io);
  music = &musicObject;

  music->PlaySongInit(16);

  byte snakeId = uniqueId();
  TaskInterface ctxSnake(snakeId, addTask, deleteTask);
  new (&currentProgram.snake) Snake(ctxSnake, snakeId, io);
}

void loop() {
  for (int i = 0; i < MAX_TASKS; i++)
  {
    if (tasks[i].isActive && millis() >= tasks[i].nextTaskTime)
    {
      TaskInterface ctx(tasks[i].id, addTask, deleteTask);

      int newInterval = tasks[i].callback(ctx, tasks[i].object); 

      if (newInterval != -1)
      {
        tasks[i].interval = newInterval;
      }
      if (tasks[i].oneTime) tasks[i].isActive = false;

      tasks[i].nextTaskTime = tasks[i].nextTaskTime + tasks[i].interval;
    }
  }
}