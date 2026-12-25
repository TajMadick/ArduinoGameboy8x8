#include "Screen.h"

// man muss beim auslesen das col umdrehen -> 0 .. 7, 1 .. 6, 2.. 5
// da die Cols von links nach rechts steigen
// jedoch die Potenzen die Bits von rechts nach links steigen
bool Screen::getPixelBitMatrix(byte matrix[8], Coords tile)
{
  return matrix[tile.row] & (1 << (7-tile.col));
}

void Screen::setPixelBitMatrix(byte matrix[8], Coords tile, bool set)
{
  if (set) matrix[tile.row] |= (1 << (7-tile.col));
  else matrix[tile.row] &= ~(1 << (7-tile.col));
}

bool Screen::togglePixelBitMatrix(byte matrix[8], Coords tile)
{
  matrix[tile.row] ^= (1 << (7-tile.col));
  return getPixelBitMatrix(matrix, tile);
}

void Screen::init()
{
  lc.shutdown(0, false);
  /* Set the brightness to a medium values */
  lc.setIntensity(0, 8);
  /* and clear the display */
  lc.clearDisplay(0);
}

void Screen::blinkPixel()
{
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      Coords tile = {i, j};
      if (getPixelBitMatrix(blinking, tile))
      {
        bool newState = togglePixelBitMatrix(screen, tile);
        lc.setLed(0, 7-j, i, newState);
      }
    }
  }
}

void Screen::drawScreen(bool (*isSomethingOnTileWrapper)(Coords, void*), void* object) 
{
  // wenn screen normal
  // lc.setLed(0, playerChoords.row, playerChoords.col, true);
  // wenn screen in breadboard steckt (90° im Uhrzeigersinn gedreht)
  // lc.setLed(0, 7-playerChoords.col, playerChoords.row, true);

  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 8; j++) {
      Coords tile = {i, j};

      // wenn Tile blinked nicht behandeln
      if (getPixelBitMatrix(blinking, tile)) continue;

      bool currentTileSet = isSomethingOnTileWrapper(tile, object);
      bool prevScreenTileSet = getPixelBitMatrix(screen, tile);

      // Pixel setzen oder leeren nur wenn gerade Gegenteil ist
      if (prevScreenTileSet && !currentTileSet) 
      {
        lc.setLed(0, 7-j, i, false);
        setPixelBitMatrix(screen, tile, false);
      }

      if (!prevScreenTileSet && currentTileSet) 
      {
        lc.setLed(0, 7-j, i, true);
        setPixelBitMatrix(screen, tile, true);
      }
    }
  }
}

void Screen::startBlinkingPixel(Coords tile)
{
  setPixelBitMatrix(blinking, tile, 1);
}

void Screen::stopBlinkingPixel(Coords tile)
{
  setPixelBitMatrix(blinking, tile, 0);
}

void Screen::stopBlinkingAllPixel()
{
  for (byte i = 0; i < 8; i++)
  {
    blinking[i] = 0;
  }
}