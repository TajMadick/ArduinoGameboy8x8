#pragma once

#include <Arduino.h>
#include "Debug.h"
#include "Types.h"
#include "Constants.h"
#include "TaskGroup.h"
#include "Sprites.h"

// DO NOT DELETE
#include "Screen.h"
#include "Button.h"
#include "Joystick.h"
#include "MusicPlayer.h"

class Menu : public TaskGroup
{
  private:
    IO io;

    // -2: Mute | -1: Play | 0: Shuffle | 1: 1. Lied...
    int currentMusic = -1;
    // 0: Level 1 | 1: Level 2 | 2: Level 3 | 3: Level 4
    int currentDifficulty = 1;
    // 0: Snake, 1: Pong
    int currentGame = 0;

    int currentSettingsRow = 0;

    byte displayMatrix[8];
    byte displayMatrixForRow = -1;
    byte displayMatrixForCol = -2;
    unsigned long lastAnimationUpdate = 0;
    byte currentFrame = 0;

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
    Menu(Interfaces taskInterfaces, IO io);
    ~Menu();
};