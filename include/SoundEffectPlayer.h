#pragma once

#include <Arduino.h>
#include "Debug.h"
#include "TaskInterface.h"
#include "TaskGroup.h"
#include "MusicPlayer.h"

// Inn io drinnen - DO NOT DELETE -
#include "Buzzer.h"

class SoundEffectPlayer : public TaskGroup
{
  private:
    IO io;
    MusicPlayer* musicPlayer;

  public: 
    SoundEffectPlayer(Interfaces taskInterfaces, IO io, MusicPlayer* musicPlayer);
    void warningSound();
    void successSound();
};