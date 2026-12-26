#include "MusicPlayer.h"

MusicPlayer::MusicPlayer(Interfaces taskInterfaces, IO io): 
  TaskGroup(taskInterfaces, TG_TPYE::MUSICPLAYER), io(io) 
{
  nextNoteInSong = addChild({0, NextNoteInSongWrapper, this});
}

// das is so giggity shit hab ich mir von KI helfen lassen Prinzip nennt sicher aber
// Format-Preserving Encryption -> es können nur gleiche Inputs zu gleichen Outputs führen
int MusicPlayer::GetShuffledSong(int seed, int index, int totalSongs)
{
  // wie viele bits braucht man um alle Songs darzustellen
  byte bits = 0;
  for (int t = totalSongs; t >= 1; bits++) t >>= 1;

  // setzt die Bits die über das MSB rausgehen beim shuffle wieder auf 0
  int bitmask = (1<<bits) - 1;

  int unevenSeed = ((seed * 1664525 + 1013904223) | 1) & bitmask;

  while(true)
  {
    for (int i = 0; i < 3; i++)
    {
      index ^= (seed >> (i * 3)) & bitmask;
      index = (index * unevenSeed) & bitmask;     
      index ^= (index >> (bits / 2));
    }

    if (index < totalSongs) return index;
  }
}

void MusicPlayer::HandleSongTransition()
{
  io.buzzer->BuzzerNoTone(Music);
  nextNoteInSong->nextTaskTime = millis() + MUSICPLAYER_DELAY_CHANGE;
}

// -2: Mute, -1: Play, 0: Shuffle, 1: 1. Lied...
void MusicPlayer::LoadRecord(int songIndex)
{
  if (songIndex == -2) 
  {
    UnloadRecord();
  }
  else if (songIndex == -1) 
  {
    state = PLAYLIST;
    currentSongIndex = 0;
    currentSongTask =  {
      songs[0],
      0,
    };
    HandleSongTransition();
  }
  else if (songIndex == 0) 
  {
    state = SHUFFLE;
    seedForShuffle = analogRead(EMPTY_ANALOG);
    currentSongIndex = 0;
    currentSongTask = {
      songs[GetShuffledSong(seedForShuffle, currentSongIndex, songCount)],
      0
    };
    HandleSongTransition();
  }
  else 
  {
    state = RECORD_LOADED;
    currentSongIndex = songIndex-1;
    currentSongTask =  {
      songs[songIndex-1],
      0,
    };
    HandleSongTransition();
  }
}

void MusicPlayer::UnloadRecord()
{
  state = EMPTY;
  io.buzzer->BuzzerNoTone(Music);
}


int MusicPlayer::GetCurrentSongIndex()
{
  if (state == EMPTY) return -1;

  if (state == SHUFFLE) 
  {
    return GetShuffledSong(seedForShuffle, currentSongIndex, songCount)+1; 
  }

  return currentSongIndex+1;
}

void MusicPlayer::StopSong()
{
  if (state == EMPTY) return;

  playing = false;
  // restdauer berechnen
  currentNote.durationLeft = currentNote.durationMs - (millis() - currentNote.startedAt);
  DEBUG_PRINT("DURATION LEFT: ");
  DEBUG_PRINTLN(currentNote.durationLeft);
  io.buzzer->BuzzerNoTone(Music);
}

int MusicPlayer::NextNoteInSongWrapper(TaskInterface& ctx, void* object)
{
  MusicPlayer* self = static_cast<MusicPlayer*>(object);
  // wenn music nicht activ ist
  if (self->state == EMPTY || !self->playing) return 0;

  int pause = self->NextNoteInSong();

  return pause;
}

int MusicPlayer::ResumeSongWrapper(TaskInterface& ctx, void* object)
{
  static_cast<MusicPlayer*>(object)->ResumeSong(ctx, object);
  return 0;
}

void MusicPlayer::ResumeSong(TaskInterface& ctx, void* object)
{
  if (state == EMPTY) return;

  playing = true;

  // Note nur neu anspielen wenn länger als MUSICPLAYER_CUTOFF_RESUME
  if (currentNote.durationLeft > MUSICPLAYER_CUTOFF_RESUME)
  {
    // Pause nach dem Ton ausrechnen (10% Pause)
    int pause = currentNote.durationMs * 0.1;

    // Die restliche Dauer des Tons wird gespielt
    io.buzzer->BuzzerPlayTone(taskInterfaces.addRootTask, currentNote.frequency, 
      currentNote.durationLeft - pause, Music);
  }

  // nextNoteInSong Tasks soll erst nach diesem Ton weitermachen
  nextNoteInSong->interval = currentNote.durationLeft;
  nextNoteInSong->nextTaskTime = millis() + currentNote.durationLeft;
  DEBUG_PRINT("Interval Stuff: ");
  DEBUG_PRINT(nextNoteInSong->interval);
  DEBUG_PRINT(" ");
  DEBUG_PRINTLN(nextNoteInSong->nextTaskTime);
}

int MusicPlayer::NextNoteInSong()
{
  int divider = 0;
  int noteDuration = 0;

  Song song = currentSongTask.song;

  divider = pgm_read_word_near(song.melody+currentSongTask.currentNote + 1);
  if (divider > 0) {
    // regular note, just proceed
    noteDuration = (song.wholenote) / divider;
  } else if (divider < 0) {
    // dotted notes are represented with negative durations!!
    noteDuration = (song.wholenote) / abs(divider);
    noteDuration *= 1.5; // increases the duration in half for dotted notes
  }

  int frequency = pgm_read_word_near(song.melody+currentSongTask.currentNote);
  currentNote.frequency = frequency;
  currentNote.durationMs = noteDuration;
  currentNote.startedAt = millis();

  if (pgm_read_word_near(song.melody+currentSongTask.currentNote) == 0) {
    io.buzzer->BuzzerNoTone();
  }
  else { 
    // we only play the note for 90% of the duration, leaving 10% as a pause
    io.buzzer->BuzzerPlayTone(taskInterfaces.addRootTask, 
      pgm_read_word_near(song.melody+currentSongTask.currentNote), noteDuration * 0.9, Music);
  }

  // ich bin so dumm hab das += 2 vergessen jetzt hab ich bugs gesucht wo keine waren so lange
  currentSongTask.currentNote += 2;

  if (currentSongTask.currentNote >= song.notes * 2) 
  {
    if (state == SHUFFLE) 
    {
      currentSongIndex = (currentSongIndex+1) % songCount;
      currentSongTask.song = songs[GetShuffledSong(seedForShuffle, currentSongIndex, songCount)]; 
    }
    else if (state == PLAYLIST) 
    {
      currentSongIndex = (currentSongIndex+1) % songCount;
      currentSongTask.song = songs[currentSongIndex]; 
    }
    
    currentSongTask.currentNote = 0;
  }


  return noteDuration;
}