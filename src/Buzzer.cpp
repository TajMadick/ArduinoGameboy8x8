#include "Buzzer.h"


Buzzer::Buzzer()
{}

int Buzzer::BuzzerNoToneWrapper(TaskInterface& ctx, void* object)
{
  static_cast<Buzzer*>(object)->BuzzerNoTone();
  return -1;
}

void Buzzer::BuzzerNoTone()
{
  if (millis() >= toneTill)
  {
    noTone(BUZZER_PIN);
    pinMode(BUZZER_PIN, INPUT);
    tonePrio = None;
  }
}

// Vielleicht noch Tokens einbauen mit ID und Buffer
void Buzzer::BuzzerPlayTone(Task* (*addRootTask)(NewTaskParameters params), 
  unsigned int frequency, unsigned long duration, BuzzerPriority prio)
{
  if (prio >= tonePrio || millis() > toneTill)
  {
    // neuen Ton setzen
    tonePrio = prio;
    toneTill = millis() + duration;

    // Ton abspielen
    pinMode(BUZZER_PIN, INPUT);
    tone(BUZZER_PIN, frequency, duration);

    // als RootTask eintragen, da dieser nicht gestoppt werden soll, wenn ein
    // Programm beendet wird
    addRootTask({duration, BuzzerNoToneWrapper, this, true});
  }
}