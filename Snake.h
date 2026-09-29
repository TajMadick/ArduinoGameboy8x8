#pragma once

#include <Arduino.h>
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

    Joystick joystick;
    Screen screen;
    
    void move();
    int moveTask(TaskInterface& ctx);

    void renderScreen();
    int renderScreenTask(TaskInterface& ctx);

    void changeDir(); 
    int changeDirTask(TaskInterface& ctx);

    bool isSnakePieceOnTile(Coords tile);
    bool isAppleOnTile(Coords tile);
    bool isSomethingOnTile(Coords tile);
    void spawnNewApple(Coords tile);
    void spawnNewAppleOnRandomTile();
    Coords calcNewTile(Coords oldTile, DIRECTION dir);

  public:
    Snake(TaskInterface& ctx, byte id);
    ~Snake();

};