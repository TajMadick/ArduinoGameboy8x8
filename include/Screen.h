#pragma once

#include <Arduino.h>
#include "Debug.h"
#include <LedControl.h>

#include "Types.h"
#include "Constants.h"

class Screen 
{
  private:
    byte screen[8];
    byte blinking[8];
    LedControl lc = LedControl(DIN_PIN, CLK_PIN, CS_PIN, 1);

    bool getPixelBitMatrix(byte matrix[8], Coords tile);
    void setPixelBitMatrix(byte matrix[8], Coords tile, bool set);
    bool togglePixelBitMatrix(byte matrix[8], Coords tile);

  public:
    void init();
    void blinkPixel();
    void drawScreen(bool (*isSomethingOnTileWrapper)(Coords, void*), void* object);
    void startBlinkingPixel(Coords tile);
    void stopBlinkingPixel(Coords tile);
    void stopBlinkingAllPixel();
};