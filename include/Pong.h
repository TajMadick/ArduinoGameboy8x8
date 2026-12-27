#pragma once

#include <Arduino.h>
#include "Debug.h"
#include "Types.h"
#include "Constants.h"
#include "TaskGroup.h"
#include "TaskInterface.h"

// IOs
#include "Screen.h"
#include "SoundEffectPlayer.h"
#include "Joystick.h"

class Pong : public TaskGroup
{
  private:
    IO io;
    byte playerPaddlePos = 3;
    DIRECTION playerPaddleNextDir = NONE;
    byte cpuPaddlePos = 3;

    float ballPosX = 4;
    float ballPosY = 3;
    float ballDirX = -1;
    float ballDirY = -1;
    Coords roundedBallPos = {round(ballPosY), round(ballPosX)};

    int ballInterval;
    int movingInterval;


    void movePaddle();
    static int movePaddleWrapper(TaskInterface& ctx, void* object);

    void moveBall();
    static int moveBallWrapper(TaskInterface& ctx, void* object);
    
    bool isSomethingOnTile(Coords tile);
    static bool isSomethingOnTileWrapper(Coords tile, void* object);

    void renderScreen();
    static int renderScreenWrapper(TaskInterface& ctx, void* object);

    void inputDir();
    static int inputDirWrapper(TaskInterface& ctx, void* object);

    void changeGameState(GAME_STATE newState);  

  public:
    Pong(Interfaces taskInterfaces, IO io, int difficulty);
    ~Pong();
};