#include "Buzzer.h"

Buzzer::Buzzer()
{

}

void Buzzer::warningSound(TaskInterface ctx)
{
  BuzzerPlayTone(BUZZER_WARNING_FREQUENCY, BUZZER_WARNING_DURATION);
  alarmBusyTill = millis() + BUZZER_WARNING_DURATION;
  ctx.addChild({BUZZER_WARNING_DURATION, BuzzerNoToneTask, this, true});
}

int Buzzer::BuzzerNoToneTask(TaskInterface& ctx, void* object)
{
  static_cast<Buzzer*>(object)->BuzzerNoTone();
  return 0;
}

void Buzzer::BuzzerNoTone()
{
  if (millis() >= alarmBusyTill)
  {
    noTone(BUZZER_PIN);
    pinMode(BUZZER_PIN, INPUT);
  }
}

void Buzzer::BuzzerPlayTone(unsigned int frequency, unsigned long duration)
{
  if (millis() >= alarmBusyTill)
  {
    pinMode(BUZZER_PIN, INPUT);
    tone(BUZZER_PIN, frequency, duration);
  }
}