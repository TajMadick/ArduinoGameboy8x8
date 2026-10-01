#pragma once

#include <Arduino.h>
#include "Songs.h"
#include "TaskInterface.h"

class MusicPlayer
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


    MusicPlayer(int pin);
    static int PlaySongContinueWrapper(TaskInterface& ctx, void* object);
    int PlaySongContinue();

    static int BuzzerNoToneWrapper(TaskInterface& ctx, void* object);
    void BuzzerNoTone();

    void PlaySongInit(int songIndex);
    void PlaySongStop();
};