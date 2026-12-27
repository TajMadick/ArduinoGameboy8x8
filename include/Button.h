#pragma once

#include <Arduino.h>
#include "Debug.h"
#include "Constants.h"

class Button
{
  private:
    unsigned long lastButtonRegister = 0;

  public:
    Button();
    bool isPressed();

    bool buttonAllowed(int delay);
    void setButton();
};
