#pragma once

#include <Arduino.h>
#include "Constants.h"

class Buzzer
{
  public:
    Buzzer();
    void playSound(int frequency, int duration);
};