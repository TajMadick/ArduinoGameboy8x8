#pragma once

#include <Arduino.h>

class Buzzer
{
  private:
    const byte buzzer = 7;

  public:
    Buzzer();
    void playSound(int frequency, int duration);
};