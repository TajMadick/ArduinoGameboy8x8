#define EMPTY_ANALOG 5

#include "Screen.h"
#include "Joystick.h"
#include "Buzzer.h"
#include "Types.h"
#include "Music.h"

Coords snakePieces[64] = { { 3, 3 }, { 3, 2 }, { 3, 1 } };
int snakeLength = 3;
Coords appleTile = { 3, 6 };
bool gameOver = false;
DIRECTION currentDir = RIGHT;
DIRECTION nextDir = NONE;

Screen screen;
Joystick joystick;
Music music(11);
//Buzzer buzzer;

void setup() {
  randomSeed(analogRead(EMPTY_ANALOG));
  Serial.begin(9600);

  music.PlaySongTaskInit(12);
  music.PlaySongTaskStop();
  spawnNewApple(appleTile);
}

/*
void move() {
  if (nextDir != NONE) {
    currentDir = nextDir;
    nextDir = NONE;
  }

  Coords newHeadTile = calcNewTile(snakePieces[0], currentDir);
  Coords lastSnakePiece = snakePieces[snakeLength - 1];

  if (newHeadTile.col < 0 || newHeadTile.col > 7 || newHeadTile.row < 0 || newHeadTile.row > 7) {
    //buzzer.playSound(100, 250);
    gameOver = true;
    return;
  }

  // -1 da das letzte Snake Piece wegmoved
  for (int i = 0; i < snakeLength-1; i++) {
    if (newHeadTile.row == snakePieces[i].row && newHeadTile.col == snakePieces[i].col) {
      //buzzer.playSound(100, 250);
      gameOver = true;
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
    screen.stopBlinkingPixel(appleTile);
    spawnNewAppleOnRandomTile();
  }
}

bool isSnakePieceOnTile(Coords tile) 
{
  for (int i = 0; i < snakeLength; i++) {
    if (tile.row == snakePieces[i].row && tile.col == snakePieces[i].col) return true;
  }

  return false;
}

bool isAppleOnTile(Coords tile) 
{
  if (tile.row == appleTile.row && tile.col == appleTile.col) return true;

  return false;
}

bool isSomethingOnTile(Coords tile) 
{
  if (isAppleOnTile(tile) || isSnakePieceOnTile(tile)) return true;
  return false;
} 

void spawnNewApple(Coords tile) 
{
  screen.startBlinkingPixel(tile, 200);
  appleTile = tile;
}

void spawnNewAppleOnRandomTile() 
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

Coords calcNewTile(Coords oldTile, DIRECTION dir) {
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

void changeDir() {
  DIRECTION dir = joystick.getDir();

  if (dir == 4) return;
  if (currentDir == dir || nextDir == dir ) return;
  if ((currentDir == RIGHT && dir == LEFT) || 
      (currentDir == LEFT && dir == RIGHT) || 
      (currentDir == UP && dir == DOWN) || 
      (currentDir == DOWN && dir == UP)) return;

  switch (dir) {
    case 0: Serial.println("UP"); break;
    case 1: Serial.println("LEFT"); break;
    case 2: Serial.println("RIGHT"); break;
    case 3: Serial.println("DOWN"); break;
    case 4: break;
  }

  nextDir = dir;
}

*/

unsigned long moveIntervalMillis = millis();
unsigned long songTimeoutMillis = millis();
unsigned long tillBuzzerOffMillis = millis();

void loop() {
  if (music.active) 
  {
    if (tillBuzzerOffMillis <= millis())
    {
      music.BuzzerNoTone();
    }
    if (songTimeoutMillis <= millis())
    {
      // Song gibt zurück wie viele Millis bis nächste Note
      // Addiert mit Aktuellen Millis ist das die Zeit ab der der Task wieder aktiviert werden soll
      // nach 90% soll der Buzzer ausgeschalten werden (Mode: Input weil sonst mini Sound immer noch) 
      // damit zwischen den tönen 10% Pause ist
      unsigned long tillNextTone = music.PlaySongTaskContinue();
      tillBuzzerOffMillis = tillNextTone * 0.9 + songTimeoutMillis;
      songTimeoutMillis = tillNextTone + songTimeoutMillis;
    }
  }
  
  screen.drawScreen(isSomethingOnTile);

  if (!gameOver) {
    if (millis() - moveIntervalMillis >= 400) {
      move();
      moveIntervalMillis += 400;
    }

    changeDir();
  }
}
