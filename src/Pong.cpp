#include "Pong.h"

Pong::Pong(Interfaces taskInterfaces, IO io, int difficulty): 
  TaskGroup(taskInterfaces, TG_TPYE::PONG), io(io)
{
  switch (difficulty)
  {
  case 0:
    ballInterval = PONG_BALL_INTERVAL_EASY;
    movingInterval = PONG_MOVING_INTERVAL_EASY;
    break;
  case 1:
    ballInterval = PONG_BALL_INTERVAL_MID;
    movingInterval = PONG_MOVING_INTERVAL_MID;
    break;
  case 2:
    ballInterval = PONG_BALL_INTERVAL_HARD;
    movingInterval = PONG_MOVING_INTERVAL_HARD;
    break;
  case 3:
    ballInterval = PONG_BALL_INTERVAL_MAX;
    movingInterval = PONG_MOVING_INTERVAL_MAX;
    break;
  default:
    ERROR_PRINTLN("Falsche Schwierigkeit Pong");
    ballInterval = PONG_BALL_INTERVAL_MID;
    movingInterval = PONG_MOVING_INTERVAL_MID;
    break;
  }

  addChild({ballInterval, moveBallWrapper, this});
  addChild({0, renderScreenWrapper, this});
  addChild({0, inputDirWrapper, this});
  addChild({movingInterval, movePaddleWrapper, this});
}

Pong::~Pong()
{
  killTaskGroup();
}

void Pong::movePaddle()
{
  // Paddle Pos muss in Range 1-6 bleiben da die Pos die Mitte von Paddle ist
  // und das Paddle 3 breit ist
  if (playerPaddleNextDir == UP)
  {
    if (playerPaddlePos - 1 > 0) playerPaddlePos--;
  }
  else if (playerPaddleNextDir == DOWN)
  {
    if (playerPaddlePos + 1 < 7) playerPaddlePos++;
  }
  playerPaddleNextDir = NONE;

  // cpu moved paddle

}

int Pong::movePaddleWrapper(TaskInterface& ctx, void* object)
{
  static_cast<Pong*>(object)->movePaddle();
  return -1;
}

void Pong::moveBall()
{
  ballPosX = ballPosX + ballDirX;
  ballPosY = ballPosY + ballDirY;

  // schauen ob Ball reflectiert wird
}

int Pong::moveBallWrapper(TaskInterface& ctx, void* object)
{
  static_cast<Pong*>(object)->moveBall();
  return -1;
}

bool Pong::isSomethingOnTileWrapper(Coords tile, void* object)
{
  return static_cast<Pong*>(object)->isSomethingOnTile(tile);
}

bool Pong::isSomethingOnTile(Coords tile) 
{
  if (tile == roundedBallPos || 
    (tile.col == 0 && tile.row <= playerPaddlePos+1 && tile.row >= playerPaddlePos-1) ||
    (tile.col == 7 && tile.row <= cpuPaddlePos+1 && tile.row >= cpuPaddlePos-1)
  ) return true;

  return false;
} 

void Pong::renderScreen()
{
  io.screen->drawScreen(isSomethingOnTileWrapper, this);
}

int Pong::renderScreenWrapper(TaskInterface& ctx, void* object)
{
  static_cast<Pong*>(object)->renderScreen();
  return -1;
}

void Pong::inputDir()
{
  DIRECTION dir = io.joystick->getDir();
  if (dir == playerPaddleNextDir) return;

  if (dir == LEFT || dir == RIGHT) dir = NONE;

  switch (dir) {
    case 0: DEBUG_PRINTLN("UP"); break;
    case 1: DEBUG_PRINTLN("LEFT"); break;
    case 2: DEBUG_PRINTLN("RIGHT"); break;
    case 3: DEBUG_PRINTLN("DOWN"); break;
    case 4: break;
  }

  playerPaddleNextDir = dir;
}

int Pong::inputDirWrapper(TaskInterface& ctx, void* object)
{
  static_cast<Pong*>(object)->inputDir();
  return -1;
}

void Pong::changeGameState(GAME_STATE newState) 
{

}
