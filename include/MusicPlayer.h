#pragma once

#include <Arduino.h>

#include "Songs.h"
#include "TaskInterface.h"
#include "Task.h"
#include "Constants.h"
#include "Buzzer.h"

class MusicPlayer: public Task
{
  private:
    struct SongTask {
      Song song;
      int currentNote;
    };

    SongTask currentSongTask;
    TaskInterface ctx;
    IO io;

  public:
    int songCount = songCount;
    bool playing;

    MusicPlayer(TaskInterface ctx, byte id, IO io);
    static int PlaySongContinueWrapper(TaskInterface& ctx, void* object);
    int PlaySongContinue();

    void PlaySongInit(int songIndex);
    void PlaySongStop();
};