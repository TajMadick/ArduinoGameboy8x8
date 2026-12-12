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
PROGRAM currentProgramType;
Screen screen;
Joystick joystick;
Buzzer buzzer;
// Pointer zu Musikplayer und Soundeffektplayer werden in setup reingemacht
IO io = {&screen, &joystick, &buzzer, nullptr, nullptr};

void printTasks()
{
  Serial.println("------Tasks-------");
  for (int i = 0; i < MAX_TASKS; i++)
  {
    Serial.print(tasks[i].id);
    Serial.print(": ");
    Serial.print(tasks[i].activeTask);
    Serial.print(" ");
    Serial.print(tasks[i].oneTime);
    Serial.print(" ");
    Serial.print(tasks[i].interval);
    Serial.println("");
  }
  Serial.println("------------------");
}

byte uniqueId()
{
  bool unique;
  for (size_t i = 0; i < 256; i++)
  {
    unique = true;
    for (int j = 0; j < MAX_TASKS; j++)
    {
      if (tasks[j].activeTask && tasks[j].id == i)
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
    if (!tasks[i].activeTask)
    {
      tasks[i].initializeTask(uniqueId(), params);
      newTask = &tasks[i];
      break;
    }
  }
  // printTasks();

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

bool deleteTask(byte id)
{
  for (int i = 0; i < MAX_TASKS; i++)
  {
    if (tasks[i].id == id)
    {
      tasks[i].activeTask = false;
      return true;
    }
  }

  return false;
}

Interfaces interfaces = {addTaskToParent, addTask, deleteTask};

void changeProgram(PROGRAM newProgram);
void loadSnake()
{
  Serial.println("loadSnake");
  new (&currentProgram.snake) Snake(interfaces, io);
  currentProgramType = SNAKE;
}

void loadMenu()
{
  Serial.println("loadMenu");
  new (&currentProgram.menu) Menu(interfaces, io);
  currentProgramType = MENU;
}

void loadMusicPlayer()
{
  Serial.println("loadMusicPlayer");
  // static damit object nach Scope nicht gelöscht wird
  static MusicPlayer musicObject(interfaces, io);
  io.musicPlayer = &musicObject;
}

// SoundEffectPlayer darf erst nach MusicPlayer geladen werden !!!
void loadSoundEffectPlayer()
{
  Serial.println("loadSoundEffectPlayer");
  static SoundEffectPlayer soundEffectObject(interfaces, io, io.musicPlayer);
  io.soundEffectPlayer = &soundEffectObject;
}

void destructProgram()
{
  io.screen->stopBlinkingAllPixel();

  switch (currentProgramType)
  {
  case MENU:
    currentProgram.menu.~Menu();
    break;

  case SNAKE:
    currentProgram.snake.~Snake();
    break;

  default:
    break;
  }
}

void changeProgram(PROGRAM newProgram)
{
  printTasks();
  destructProgram();
  printTasks();

  switch (newProgram)
  {
  case MENU:
    loadMenu();
    break;
  case SNAKE:
    loadSnake();
    break;
  default:
    break;
  }

  printTasks();
}


void setup() {
  Serial.begin(9600);

  printTasks();

  byte musicId = uniqueId();
  TaskInterface ctxMusic(musicId, interfaces, changeProgram); 
  
  loadMusicPlayer();
  loadSoundEffectPlayer();

  //io.musicPlayer->LoadRecord(16);

  loadMenu();
}

void loop() {
  for (int i = 0; i < MAX_TASKS; i++)
  {
    if (tasks[i].activeTask && millis() >= tasks[i].nextTaskTime)
    {
      TaskInterface ctx(tasks[i].id, interfaces, changeProgram);

      int newInterval = tasks[i].callback(ctx, tasks[i].object); 

      if (newInterval != -1)
      {
        tasks[i].interval = newInterval;
      }
      if (tasks[i].oneTime) tasks[i].activeTask = false;

      tasks[i].nextTaskTime = tasks[i].nextTaskTime + tasks[i].interval;
    }
  }
}