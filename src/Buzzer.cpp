#include "Buzzer.h"

Buzzer::Buzzer()
{}

void Buzzer::warningSound()
{
  tone(BUZZER_PIN, BUZZER_WARNING_FREQUENCY, BUZZER_WARNING_DURATION);
}

void Buzzer::BuzzerNoTone()
{
  noTone(BUZZER_PIN);
}
