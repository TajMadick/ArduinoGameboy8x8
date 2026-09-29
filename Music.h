#pragma once

#include <Arduino.h>
#include "Songs.h"

class Music
{
  private:
    int buzzerPin;

    struct SongTask {
      Song song;
      int currentNote;
    };

    SongTask currentSongTask;

  public:
    int songCount = songCount;
    bool active;



    Music(int pin);
    int PlaySongTaskContinue();
    void PlaySongTaskInit(int songIndex);
    void PlaySongTaskStop();
    void BuzzerNoTone();
};