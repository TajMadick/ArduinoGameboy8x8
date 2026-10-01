#pragma once

#include <Arduino.h>

#include "Songs.h"
#include "TaskInterface.h"
#include "Constants.h"

class MusicPlayer
{
  private:
    struct SongTask {
      Song song;
      int currentNote;
    };

    SongTask currentSongTask;

  public:
    int songCount = songCount;
    bool active;


    MusicPlayer();
    static int PlaySongContinueWrapper(TaskInterface& ctx, void* object);
    int PlaySongContinue();

    static int BuzzerNoToneWrapper(TaskInterface& ctx, void* object);
    void BuzzerNoTone();

    void PlaySongInit(int songIndex);
    void PlaySongStop();
};