#include "MusicPlayer.h"
#include "Task.h"
#include "TaskInterface.h"
#include "Snake.h"
#include "Types.h"
#include "Program.h"
#include "Constants.h"
#include "Buzzer.h"
#include "Joystick.h"
#include "Screen.h"
#include "SoundEffectPlayer.h"

#include <Arduino.h>
#include <new>

Task tasks[MAX_TASKS];
Program currentProgram;
Screen screen;
Joystick joystick;
Buzzer buzzer;
// Pointer zu Musikplayer und Soundeffektplayer werden in setup reingemacht
IO io = {&screen, &joystick, &buzzer, nullptr, nullptr};

byte uniqueId()
{
  bool unique;
  for (size_t i = 0; i < 256; i++)
  {
    unique = true;
    for (int j = 0; j < MAX_TASKS; j++)
    {
      if (tasks[j].runInIntervals && tasks[j].id == i)
      {
        unique = false;
        break;
      } 
    }
    if (unique) return i;
  }
  return -1;
}

Task* addTask(NewTaskParameters params)
{
  Task* newTask = nullptr;
  for (int i = 0; i < MAX_TASKS; i++)
  {
    if (!tasks[i].runInIntervals)
    {
      tasks[i].initializeTask(uniqueId(), params);
      newTask = &tasks[i];
      break;
    }
  }
  return newTask;
}

Task* addTaskToParent(byte parentId, NewTaskParameters params)
{
  Task* newTask = addTask(params);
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
      tasks[i].runInIntervals = false;
    }
  }
}

Interfaces interfaces = {addTaskToParent, addTask, deleteTask};

void setup() {
  Serial.begin(9600);

  byte musicId = uniqueId();
  TaskInterface ctxMusic(musicId, interfaces); 
  // static damit Objekt nicht nach setup zerstört wird
  static MusicPlayer musicObject(ctxMusic, io);
  musicObject.initializeTask(musicId);
  io.musicPlayer = &musicObject;

  byte soundEffectId = uniqueId();
  TaskInterface ctxSoundEffect(soundEffectId, interfaces); 
  static SoundEffectPlayer soundEffectObject(ctxSoundEffect, io, &musicObject);
  soundEffectObject.initializeTask(soundEffectId);
  io.soundEffectPlayer = &soundEffectObject;

  io.musicPlayer->LoadRecord(16);

  byte snakeId = uniqueId();
  TaskInterface ctxSnake(snakeId, interfaces);
  new (&currentProgram.snake) Snake(ctxSnake, io);
  currentProgram.snake.initializeTask(snakeId);
}

void loop() {
  for (int i = 0; i < MAX_TASKS; i++)
  {
    if (tasks[i].runInIntervals && millis() >= tasks[i].nextTaskTime)
    {
      TaskInterface ctx(tasks[i].id, interfaces);

      int newInterval = tasks[i].callback(ctx, tasks[i].object); 

      if (newInterval != -1)
      {
        tasks[i].interval = newInterval;
      }
      if (tasks[i].oneTime) tasks[i].runInIntervals = false;

      tasks[i].nextTaskTime = tasks[i].nextTaskTime + tasks[i].interval;
    }
  }
}