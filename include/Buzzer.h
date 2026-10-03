#pragma once

#include <Arduino.h>
#include "Constants.h"
#include "TaskInterface.h"

class Buzzer
{
  private:
    TaskInterface ctx;

  public:
    Buzzer(TaskInterface ctx);
    void warningSound();
    static void BuzzerNoToneTask(TaskInterface& ctx, void* object);
    static void BuzzerNoTone();
    static void BuzzerPlayTone(unsigned int frequency, unsigned long duration);
};