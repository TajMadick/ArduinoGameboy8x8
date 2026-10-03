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
    static void BuzzerNoTone(TaskInterface& ctx, void* object);
};