#pragma once

#include <Arduino.h>
#include "Types.h"

class Joystick
{
  private:
    const byte joystick_x = 0;
    const byte joystick_y = 1;
    const byte joystick_click = 2;
  

  public:
    Joystick();
    DIRECTION getDir();
};