#pragma once

#include <Arduino.h>
#include "Constants.h"
#include "Types.h"
#include "TaskInterface.h"

class Buzzer
{
  private:  
    BuzzerPriority tonePrio = None;
    unsigned long toneTill = -1;

  public:
    Buzzer();
    static int BuzzerNoToneWrapper(TaskInterface& ctx, void* object);
    void BuzzerNoTone();
    void BuzzerPlayTone(TaskInterface& ctx, unsigned int frequency, unsigned long duration, BuzzerPriority prio);
};