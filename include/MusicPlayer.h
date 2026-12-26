#pragma once

#include <Arduino.h>
#include "Debug.h"

#include "Songs.h"
#include "TaskInterface.h"
#include "TaskGroup.h"
#include "Constants.h"

// in IO drinnen - DO NOT DELETE -
#include "Buzzer.h"

class MusicPlayer : public TaskGroup
{
  private:
    struct SongTask {
      Song song;
      int index;
      int currentNote;
    };

    struct PlayableNote {
      int frequency;
      int durationMs;
      unsigned long startedAt;
      int durationLeft;
    };

    int seedForShuffle;

    Task* nextNoteInSong;

    SongTask currentSongTask;
    int currentSongIndex;
    PlayableNote currentNote;
    IO io;

    int NextNoteInSong();
    void HandleSongTransition();
    void ResumeSong(TaskInterface& ctx, void* object);
    int GetShuffledSong(int seed, int index, int totalSongs);

  public:
    int songCount = allSongsCount;
    bool playing = true;
    MUSIK_PLAYER_STATE state = EMPTY;

    MusicPlayer(Interfaces taskInterfaces, IO io);

    static int NextNoteInSongWrapper(TaskInterface& ctx, void* object);
    static int ResumeSongWrapper(TaskInterface& ctx, void* object);

    void LoadRecord(int songIndex);
    void UnloadRecord();
    void StopSong();

    int GetCurrentSongIndex(); 
};