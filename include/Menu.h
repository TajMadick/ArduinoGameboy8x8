#pragma once

#include <Arduino.h>
#include "Task.h"

// DO NOT DELETE
#include "Screen.h"
#include "Joystick.h"
#include "MusicPlayer.h"
#include "SoundEffectPlayer.h"

class Menu : public Task
{
  private:
    IO io;
    TaskInterface ctx;

    void renderScreen();
    static int renderScreenWrapper(TaskInterface& ctx, void* object);

    bool isSomethingOnTile(Coords tile);
    static bool isSomethingOnTileWrapper(Coords tile, void* object);

  public:
    Menu(TaskInterface ctx, IO io);
    ~Menu();
};