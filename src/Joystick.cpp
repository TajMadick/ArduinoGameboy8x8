#include "Joystick.h"

Joystick::Joystick()
{
  pinMode(JOYSTICK_CLICK_PIN, INPUT);
  digitalWrite(JOYSTICK_CLICK_PIN, HIGH);
}

DIRECTION Joystick::getDir() {
  short xTilt = analogRead(JOYSTICK_X_PIN);
  short yTilt = analogRead(JOYSTICK_Y_PIN);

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

bool Joystick::isPressed()
{
  // wegen Pull Up Wiederstand Button auf LOW ist gedrückt
  if (digitalRead(JOYSTICK_CLICK_PIN) == LOW) return true;
  return false;
}