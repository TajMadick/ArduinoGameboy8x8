#pragma once

#include <Arduino.h>
#include "Types.h"
#include "Constants.h"

class Joystick
{
  public:
    Joystick();
    DIRECTION getDir();
    bool isPressed();
};