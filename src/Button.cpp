#include "Button.h"


Button::Button()
{
  pinMode(BUTTON_PIN, INPUT);
  digitalWrite(BUTTON_PIN, HIGH);
}

bool Button::isPressed()
{
  // Pull UP!
  if (digitalRead(BUTTON_PIN) == LOW)
  {
    return true;
  }
  return false;
}

bool Button::buttonAllowed(int delay)
{
  if (lastButtonRegister + delay <= millis())
  {
    return true;
  }
  return false;
}

void Button::setButton()
{
  lastButtonRegister = millis();
}
