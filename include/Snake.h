#pragma once

#include <Arduino.h>

#include "Constants.h"
#include "Types.h"
#include "Task.h"
#include "TaskInterface.h"
#include "Joystick.h"
#include "Screen.h"

class Snake: public Task
{
  private:
    Coords snakePieces[64] = { { 3, 3 }, { 3, 2 }, { 3, 1 } };
    int snakeLength = 3;
    Coords appleTile = { 3, 6 };
    bool gameOver = false;
    DIRECTION currentDir = RIGHT;
    DIRECTION nextDir = NONE;
    const int speed = 400;

    Joystick joystick;
    Screen screen;
    
    void move();
    static int moveWrapper(TaskInterface& ctx, void* object);

    void renderScreen();
    static int renderScreenWrapper(TaskInterface& ctx, void* object);

    void blinkPixel();
    static int blinkPixelWrapper(TaskInterface& ctx, void* object);

    void changeDir(); 
    static int changeDirWrapper(TaskInterface& ctx, void* object);

    bool isSomethingOnTile(Coords tile);
    static bool isSomethingOnTileWrapper(Coords tile, void* object);

    bool isSnakePieceOnTile(Coords tile);
    bool isAppleOnTile(Coords tile);
    void spawnNewApple(Coords tile);
    void spawnNewAppleOnRandomTile();
    Coords calcNewTile(Coords oldTile, DIRECTION dir);

  public:
    Snake(TaskInterface& ctx, byte id);
    ~Snake();
};