#include "Buzzer.h"

Buzzer::Buzzer()
{
  pinMode(BUZZER_PIN, OUTPUT);
}

void Buzzer::playSound(int frequency, int duration) {
  double delayInSeconds = (1.0 / frequency) / 2;
  double delayInMilliseconds = delayInSeconds * 1000;
  double delayInMicroseconds = delayInMilliseconds * 1000;
  int loops = duration / (delayInMilliseconds * 2);
  for (int i = 0; i < loops; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delayMicroseconds(delayInMicroseconds);
    digitalWrite(BUZZER_PIN, LOW);
    delayMicroseconds(delayInMicroseconds);
  }
}