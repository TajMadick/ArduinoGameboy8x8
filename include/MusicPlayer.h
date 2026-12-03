#pragma once

#include <Arduino.h>

#include "Songs.h"
#include "TaskInterface.h"
#include "Task.h"
#include "Constants.h"

// in IO drinnen - DO NOT DELETE -
#include "Buzzer.h"

class MusicPlayer : public Task
{
  private:
    struct SongTask {
      Song song;
      int currentNote;
    };

    struct PlayableNote {
      int frequency;
      int durationMs;
    };

    SongTask currentSongTask;
    PlayableNote currentNote;
    TaskInterface ctx;
    IO io;

  public:
    int songCount = songCount;
    bool playing = false;
    MUSIK_PLAYER_STATE state = EMPTY;

    MusicPlayer(TaskInterface ctx, IO io);
    static int NextNoteInSongWrapper(TaskInterface& ctx, void* object);
    int NextNoteInSong();
    void ResumeSong(TaskInterface& ctx, void* object);
    static int ResumeSongWrapper(TaskInterface& ctx, void* object);

    void LoadRecord(int songIndex);
    void StopSong();
};