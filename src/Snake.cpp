#include "Snake.h"

Snake::Snake(Interfaces taskInterfaces, IO io, int difficulty): 
  TaskGroup(taskInterfaces, TG_TPYE::SNAKE), io(io)
{
  randomSeed(analogRead(EMPTY_ANALOG));
  spawnNewApple(appleTile);

  switch (difficulty)
  {
  case 0:
    movingInterval = SNAKE_MOVING_INTERVAL_EASY;
    break;
  case 1:
    movingInterval = SNAKE_MOVING_INTERVAL_MID;
    break;
  case 2:
    movingInterval = SNAKE_MOVING_INTERVAL_HARD;
    break;
  case 3:
    movingInterval = SNAKE_MOVING_INTERVAL_MAX;
    break;
  default:
    DEBUG_PRINTLN("Falsche Schwierigkeit an Snake gegeben");
    movingInterval = SNAKE_MOVING_INTERVAL_MID;
    break;
  }

  addChild({0, renderScreenWrapper, this});
  addChild({SCREEN_BLINKING_INTERVAL, blinkPixelWrapper, this});
  addChild({0, changeDirWrapper, this});
  moveTask = addChild({movingInterval, moveWrapper, this});
}

Snake::~Snake()
{
  killTaskGroup();
}

int Snake::moveWrapper(TaskInterface& ctx, void* object) 
{
  static_cast<Snake*>(object)->move();
  return -1;
}

void Snake::move() 
{
  if (nextDir != NONE) {
    currentDir = nextDir;
    nextDir = NONE;
  }

  Coords newHeadTile = calcNewTile(snakePieces[0], currentDir);
  Coords lastSnakePiece = snakePieces[snakeLength - 1];

  if (newHeadTile.col < 0 || newHeadTile.col > 7 || newHeadTile.row < 0 || newHeadTile.row > 7) {
    io.soundEffectPlayer->warningSound();
    changeGameState(NOT_PLAYING);
    return;
  }

  // -1 da das letzte Snake Piece wegmoved
  for (int i = 0; i < snakeLength-1; i++) {
    if (newHeadTile.row == snakePieces[i].row && newHeadTile.col == snakePieces[i].col) {
      io.soundEffectPlayer->warningSound();
      changeGameState(NOT_PLAYING);
      return;
    }
  }

  for (int i = snakeLength; i > 0; i--) {
    snakePieces[i] = snakePieces[i - 1];
  }

  snakePieces[0] = newHeadTile;

  // hat Apfel gegessen
  if (newHeadTile.row == appleTile.row && newHeadTile.col == appleTile.col) {
    snakePieces[snakeLength] = lastSnakePiece;
    snakeLength++;
    io.screen->stopBlinkingPixel(appleTile);

    // wenn snake so lang ist wie Felder dann hat gewonnen
    if (snakeLength == 64)
    {
      io.soundEffectPlayer->successSound();
      changeGameState(NOT_PLAYING);
      return;
    }
    
    spawnNewAppleOnRandomTile();
  }
}

void Snake::changeGameState(SNAKE_GAME_STATE newState)
{
  if (gameState == newState) return;

  switch (newState)
  {
  case PLAYING: 
    moveTask = addChild({movingInterval, moveWrapper, this});
    break;
  case NOT_PLAYING:
    if (moveTask)
    {
      deleteChild(moveTask->id);
    }

    addChild({0, listenToButtonWrapper, this});
    break;
  default:
    break;
  }
}

int Snake::listenToButtonWrapper(TaskInterface& ctx, void* object)
{
  static_cast<Snake*>(object)->listenToButton(ctx);
  return -1;
}

void Snake::listenToButton(TaskInterface& ctx)
{
  if (!io.joystick->joystickButtonAllowed(JOYSTICK_BUTTON_DELAY)) return;

  if (io.joystick->isPressed()) 
  {
    io.joystick->setJoystickButton();
    ctx.changeProgram(MENU);
  }
}

bool Snake::isSnakePieceOnTile(Coords tile) 
{
  for (int i = 0; i < snakeLength; i++) {
    if (tile.row == snakePieces[i].row && tile.col == snakePieces[i].col) return true;
  }

  return false;
}

bool Snake::isAppleOnTile(Coords tile) 
{
  if (tile.row == appleTile.row && tile.col == appleTile.col) return true;

  return false;
}

bool Snake::isSomethingOnTileWrapper(Coords tile, void* object)
{
  return static_cast<Snake*>(object)->isSomethingOnTile(tile);
}

bool Snake::isSomethingOnTile(Coords tile) 
{
  if (isAppleOnTile(tile) || isSnakePieceOnTile(tile)) return true;
  return false;
} 

void Snake::spawnNewApple(Coords tile) 
{
  io.screen->startBlinkingPixel(tile);
  appleTile = tile;
}

void Snake::spawnNewAppleOnRandomTile() 
{
  // 0...max-1
  long randomNumber = random(64 - snakeLength);
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      if (!isSnakePieceOnTile({ i, j })) {
        if (randomNumber == 0) {
          spawnNewApple({i,j});
          return;
        }
        randomNumber--;
      }
    }
  }
}

Coords Snake::calcNewTile(Coords oldTile, DIRECTION dir) 
{
  Coords newTile = oldTile;
  switch (dir) {
    case 0: newTile.row--; break;
    case 1: newTile.col--; break;
    case 2: newTile.col++; break;
    case 3: newTile.row++; break;
    case 4: break;
  }

  return newTile;
}

int Snake::changeDirWrapper(TaskInterface& ctx, void* object) 
{
  static_cast<Snake*>(object)->changeDir();
  return -1;
}

void Snake::changeDir() 
{
  DIRECTION dir = io.joystick->getDir();

  if (dir == 4) return;
  if (currentDir == dir || nextDir == dir ) return;
  if ((currentDir == RIGHT && dir == LEFT) || 
      (currentDir == LEFT && dir == RIGHT) || 
      (currentDir == UP && dir == DOWN) || 
      (currentDir == DOWN && dir == UP)) return;

  switch (dir) {
    case 0: DEBUG_PRINTLN("UP"); break;
    case 1: DEBUG_PRINTLN("LEFT"); break;
    case 2: DEBUG_PRINTLN("RIGHT"); break;
    case 3: DEBUG_PRINTLN("DOWN"); break;
    case 4: break;
  }

  nextDir = dir;
}

int Snake::renderScreenWrapper(TaskInterface& ctx, void* object)
{
  static_cast<Snake*>(object)->renderScreen();
  return -1;
}

void Snake::renderScreen()
{
  io.screen->drawScreen(isSomethingOnTileWrapper, this);
}

int Snake::blinkPixelWrapper(TaskInterface& ctx, void* object)
{
  static_cast<Snake*>(object)->blinkPixel();
  return -1;
}

void Snake::blinkPixel()
{
  io.screen->blinkPixel();
}