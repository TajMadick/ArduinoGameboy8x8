#pragma once

#include <Arduino.h>
#include "Debug.h"

#include "Constants.h"
#include "Types.h"
#include "TaskGroup.h"
#include "TaskInterface.h"

// Do not Delete - I wiederholen - Do not Delete
// In Types werden diese Sachen forward declared für IO und wenn 
// man IO hernimmt muss man die Sachen die man aus IO hernimmt importieren
#include "Screen.h"
#include "Joystick.h"
#include "SoundEffectPlayer.h"

class Snake: public TaskGroup
{
  private:
    Coords snakePieces[64] = { { 3, 3 }, { 3, 2 }, { 3, 1 } };
    int snakeLength = 3;
    Coords appleTile = { 3, 6 };
    DIRECTION currentDir = RIGHT;
    DIRECTION nextDir = NONE;
    SNAKE_GAME_STATE gameState = PLAYING;
    Task* moveTask = nullptr;
    int movingInterval;

    IO io;
    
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

    void listenToButton(TaskInterface& ctx);
    static int listenToButtonWrapper(TaskInterface& ctx, void* object);

    void changeGameState(SNAKE_GAME_STATE newState);
    bool isSnakePieceOnTile(Coords tile);
    bool isAppleOnTile(Coords tile);
    void spawnNewApple(Coords tile);
    void spawnNewAppleOnRandomTile();
    Coords calcNewTile(Coords oldTile, DIRECTION dir);

  public:
    Snake(Interfaces taskInterfaces, IO io, int difficulty);
    ~Snake();
};