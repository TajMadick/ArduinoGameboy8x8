#pragma once

#include <Arduino.h>
#include <LedControl.h>

#include "Types.h"
#include "Constants.h"

class Screen 
{
  private:
    struct Blink {
      bool blinking;
      unsigned long interval;
      unsigned long lastBlinked;
    };

    byte screen[8];
    byte hidden[8];
    Blink blinkingPixel[8][8];
    LedControl lc = LedControl(DIN_PIN, CLK_PIN, CS_PIN, 1);

    bool getPixelBitMatrix(byte matrix[8], Coords tile);
    void setPixelBitMatrix(byte matrix[8], Coords tile, bool set);
    void togglePixelBitMatrix(byte matrix[8], Coords tile);

  public:
    Screen();
    void drawScreen(bool (*isSomethingOnTileWrapper)(Coords, void*), void* object);
    void blinkPixel(unsigned long &lastBlinked, Coords tile, unsigned long interval);
    void startBlinkingPixel(Coords tile, unsigned long interval);
    void stopBlinkingPixel(Coords tile);
};