#pragma once

#include <Arduino.h>
#include "Debug.h"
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
    void BuzzerNoTone(BuzzerPriority prio = None);
    // braucht eine Funktion um Tasks ohne Parent hinzuzufügen
    void BuzzerPlayTone(Task* (*addRootTask)(NewTaskParameters params), 
      unsigned int frequency, unsigned long duration, BuzzerPriority prio);
};