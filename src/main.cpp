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
  DEBUG_PRINTLN("------Tasks-------");
  for (int i = 0; i < MAX_TASKS; i++)
  {
    DEBUG_PRINT(tasks[i].id);
    DEBUG_PRINT(": ");
    DEBUG_PRINT(tasks[i].activeTask);
    DEBUG_PRINT(" ");
    DEBUG_PRINT(tasks[i].oneTime);
    DEBUG_PRINT(" ");
    DEBUG_PRINT(tasks[i].interval);
    DEBUG_PRINT(" ");
    DEBUG_PRINT(reinterpret_cast<uintptr_t>(tasks[i].callback), HEX);
    DEBUG_PRINTLN("");
  }
  DEBUG_PRINTLN("------------------");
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
  DEBUG_PRINTLN("Keine Unique Id gefunden");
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
      DEBUG_PRINT("added Task ");
      DEBUG_PRINT(newTask->id);
      DEBUG_PRINT(" . ");
      DEBUG_PRINTLN(reinterpret_cast<uintptr_t>(newTask->callback), HEX);
      return newTask;
    }
  }

  DEBUG_PRINTLN("Kein Platz mehr für einen neuen Task");
  return nullptr;
}

Task* addTaskToParent(byte parentId, NewTaskParameters params)
{
  Task* newTask = addTask(params);
  for (int i = 0; i < MAX_TASKS; i++)
  {
    if (tasks[i].id == parentId)
    {
      tasks[i].addChild(newTask);
      return newTask;
    }
  }
  DEBUG_PRINTLN("Kein Platz mehr in ParentTaskRef");
  return nullptr;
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

  DEBUG_PRINTLN("Task wurde nicht gefunden");
  return false;
}


void changeProgram(PROGRAM newProgram, int difficulty = 1);
Interfaces interfaces = {addTaskToParent, addTask, deleteTask, changeProgram};

void loadSnake(int difficulty)
{
  DEBUG_PRINTLN("loadSnake");
  new (&currentProgram.snake) Snake(interfaces, io, difficulty);
  currentProgramType = SNAKE;
}

void loadMenu()
{
  DEBUG_PRINTLN("loadMenu");
  new (&currentProgram.menu) Menu(interfaces, io);
  currentProgramType = MENU;
}

void loadMusicPlayer()
{
  DEBUG_PRINTLN("loadMusicPlayer");
  // static damit object nach Scope nicht gelöscht wird
  static MusicPlayer musicObject(interfaces, io);
  io.musicPlayer = &musicObject;
}

// SoundEffectPlayer darf erst nach MusicPlayer geladen werden !!!
void loadSoundEffectPlayer()
{
  DEBUG_PRINTLN("loadSoundEffectPlayer");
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

void changeProgram(PROGRAM newProgram, int difficulty = 1)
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
    loadSnake(difficulty);
    break;
  default:
    break;
  }

  printTasks();
}


void setup() {
  DEBUG_BEGIN(9600);

  printTasks();

  byte musicId = uniqueId();
  TaskInterface ctxMusic(musicId, interfaces); 
  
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
      if (i == 0)
      {
        DEBUG_PRINT(tasks[i].interval);
        DEBUG_PRINT(" . ");
        DEBUG_PRINT(tasks[i].nextTaskTime);
        DEBUG_PRINT(" . ");
        DEBUG_PRINTLN(millis());
      }
      TaskInterface ctx(tasks[i].id, interfaces);
      int newInterval = tasks[i].callback(ctx, tasks[i].object); 
      if (newInterval > 0)
      {
        DEBUG_PRINT("New Interval: ");
        DEBUG_PRINTLN(newInterval);
        printTasks();
      }
      /*
      if (newInterval == -2)
      {
        DEBUG_PRINTLN("VOR 22DD");
      }
      */

      // bei Interval negativ gleiche hernehmen (es können 
      // unterschiedliche negative Zahlen sein für Debug Purposes)
      if (newInterval > -1)
      {
        tasks[i].interval = newInterval;
      }
      if (tasks[i].oneTime) tasks[i].activeTask = false;

      // 2 Varianten
      // tasks[i].nextTaskTime = tasks[i].nextTaskTime + tasks[i].interval;
      tasks[i].nextTaskTime = millis() + tasks[i].interval;
    }
  }
}