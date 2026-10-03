#include "Buzzer.h"

Buzzer::Buzzer(TaskInterface ctx): ctx(ctx)
{}

void Buzzer::warningSound()
{
  tone(BUZZER_PIN, BUZZER_WARNING_FREQUENCY, BUZZER_WARNING_DURATION);
  ctx.addChild({BUZZER_WARNING_DURATION, BuzzerNoTone, this, true});
}

void Buzzer::BuzzerNoTone(TaskInterface& ctx, void* object)
{
  noTone(BUZZER_PIN);
}
