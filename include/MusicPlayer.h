#pragma once

#include <Arduino.h>

#include "Songs.h"
#include "TaskInterface.h"
#include "Constants.h"
#include "Buzzer.h"

class MusicPlayer
{
  private:
    struct SongTask {
      Song song;
      int currentNote;
    };

    SongTask currentSongTask;
    TaskInterface ctx;
    Buzzer buzzer;

  public:
    int songCount = songCount;
    bool active;

    MusicPlayer(TaskInterface ctx);
    static int PlaySongContinueWrapper(TaskInterface& ctx, void* object);
    int PlaySongContinue();

    void PlaySongInit(int songIndex);
    void PlaySongStop();
};