#include "Joystick.h"

Joystick::Joystick()
{
  pinMode(joystick_click, INPUT);
}

DIRECTION Joystick::getDir() {
  short xTilt = analogRead(joystick_x);
  short yTilt = analogRead(joystick_y);

  short xTiltDiffToStart = abs(xTilt - 512);
  short yTiltDiffToStart = abs(yTilt - 512);

  if (abs(xTiltDiffToStart - yTiltDiffToStart) < 50) {
    return NONE;
  }

  if (yTiltDiffToStart > xTiltDiffToStart) {
    if (yTilt > 512) {
      return UP;
    } else {
      return DOWN;
    }
  } else {
    if (xTilt < 512) {
      return RIGHT;
    } else {
      return LEFT;
    }
  }
}