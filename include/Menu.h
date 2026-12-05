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

    // -2: Mute, -1: Play, 0: Shuffle, 1: 1. Lied...
    int currentMusic = -1;
    // 0: Level 1, 1: Level 2, 2: Level 3
    int currentDifficulty = 0;
    // 0: Snake
    int currentGame = 0;

    int currentSettingsRow = 0;

    byte displayMatrix[8];
    byte displayMatrixForRow = -1;
    byte displayMatrixForCol = -2;

    unsigned long lastJoystickTrigger = 0;

    void renderScreen();
    static int renderScreenWrapper(TaskInterface& ctx, void* object);

    bool isSomethingOnTile(Coords tile);
    static bool isSomethingOnTileWrapper(Coords tile, void* object);

    void listenToJoystick();
    static int listenToJoystickWrapper(TaskInterface& ctx, void* object);

    void listenToButton(TaskInterface& ctx);
    static int listenToButtonWrapper(TaskInterface& ctx, void* object);

    bool getPixel(byte matrix[8], Coords tile);

  public:
    Menu(TaskInterface ctx, IO io);
    ~Menu();
};