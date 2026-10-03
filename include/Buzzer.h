#pragma once

#include <Arduino.h>
#include "Constants.h"
#include "TaskInterface.h"

class Buzzer
{
  private:
    unsigned long alarmBusyTill = 0;

  public:
    Buzzer();
    void warningSound(TaskInterface ctx);
    static int BuzzerNoToneTask(TaskInterface& ctx, void* object);
    void BuzzerNoTone();
    void BuzzerPlayTone(unsigned int frequency, unsigned long duration);
};