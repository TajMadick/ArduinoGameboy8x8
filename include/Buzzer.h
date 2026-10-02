#pragma once

#include <Arduino.h>
#include "Constants.h"

class Buzzer
{
  public:
    Buzzer();
    static void warningSound();
    static void BuzzerNoTone();
};