#pragma once

#include <Arduino.h>
#include "Songs.h"

class Music
{
  public:
    int songCount = songCount;

    struct SongTask {
      Song song;
      int currentNote;
      int buzzerPin;
    };

    SongTask currentSongTask;
    bool musicActive;

    Music();
    void PlaySong(int songIndex, int buzzerPin);
    unsigned long PlaySongTaskContinue();
    void PlaySongTaskInit(int songIndex, int buzzerPin);
    void BuzzerNoTone();
};