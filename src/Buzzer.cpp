#include "Buzzer.h"

Buzzer::Buzzer(TaskInterface ctx): ctx(ctx)
{}

void Buzzer::warningSound()
{
  BuzzerPlayTone(BUZZER_WARNING_FREQUENCY, BUZZER_WARNING_DURATION);
  ctx.addChild({BUZZER_WARNING_DURATION, BuzzerNoToneTask, this, true});
}

void Buzzer::BuzzerNoToneTask(TaskInterface& ctx, void* object)
{
  BuzzerNoTone();
}

void Buzzer::BuzzerNoTone()
{
  noTone(BUZZER_PIN);
  pinMode(BUZZER_PIN, INPUT);
}

void Buzzer::BuzzerPlayTone(unsigned int frequency, unsigned long duration)
{
  pinMode(BUZZER_PIN, INPUT);
  tone(BUZZER_PIN, frequency, duration);
}