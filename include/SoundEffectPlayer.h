#pragma once

#include <Arduino.h>
#include "TaskInterface.h"
#include "Task.h"
#include "MusicPlayer.h"

// Inn io drinnen - DO NOT DELETE -
#include "Buzzer.h"

class SoundEffectPlayer : public Task
{
  private:
    TaskInterface ctx;
    IO io;
    MusicPlayer* musicPlayer;

  public: 
    SoundEffectPlayer(TaskInterface ctx, IO io, MusicPlayer* musicPlayer);
    void warningSound();
};