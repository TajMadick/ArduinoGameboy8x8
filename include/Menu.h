#pragma once

#include <Arduino.h>
#include "Task.h"
#include "Sprites.h"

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

    // -1: Play, 0: Shuffle, 1: 1. Lied...
    byte currentMusic = 0;
    // 0: Snake
    byte currentGame = 0;
    byte currentDifficulty = 0;

    byte currentSettingsCol = 0;

    void renderScreen();
    static int renderScreenWrapper(TaskInterface& ctx, void* object);

    bool isSomethingOnTile(Coords tile);
    static bool isSomethingOnTileWrapper(Coords tile, void* object);

    void listenToJoystick();
    static int listenToJoystickWrapper(TaskInterface& ctx, void* object);

    bool getPixel(byte matrix[8], Coords tile);

  public:
    Menu(TaskInterface ctx, IO io);
    ~Menu();
};