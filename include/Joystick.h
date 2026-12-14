#pragma once

#include <Arduino.h>
#include "Debug.h"
#include "Types.h"
#include "Constants.h"

class Joystick
{
  private:
    unsigned long lastJoystickRegister = 0;
    unsigned long lastJoystickButtonRegister = 0;

  public:
    Joystick();
    DIRECTION getDir();
    bool isPressed();

    bool joystickAllowed(int delay);
    bool joystickButtonAllowed(int delay);

    void setJoystick();
    void setJoystickButton();
};