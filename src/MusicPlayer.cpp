#include "MusicPlayer.h"

MusicPlayer::MusicPlayer(Interfaces taskInterfaces, IO io): 
  TaskGroup(taskInterfaces, TG_TPYE::MUSICPLAYER), io(io) 
{
  addChild({0, NextNoteInSongWrapper, this});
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

// -2: Mute, -1: Play, 0: Shuffle, 1: 1. Lied...
void MusicPlayer::LoadRecord(int songIndex)
{
  if (songIndex == -2) 
  {
    state = EMPTY;
  }
  else if (songIndex == -1) 
  {
    state = PLAYLIST;
    currentSongIndex = 0;
    currentSongTask =  {
      songs[0],
      0,
    };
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
  }
  else 
  {
    state = RECORD_LOADED;
    currentSongIndex = songIndex-1;
    currentSongTask =  {
      songs[songIndex-1],
      0,
    };
  }
}

void MusicPlayer::StopSong()
{
  playing = false;
}

int MusicPlayer::NextNoteInSongWrapper(TaskInterface& ctx, void* object)
{
  MusicPlayer* self = static_cast<MusicPlayer*>(object);
  // wenn music nicht activ ist
  if (self->state == EMPTY || !self->playing) return 0;
  DEBUG_PRINTLN("vor 22DD");

  int pause = self->NextNoteInSong();

  DEBUG_PRINTLN("nach 22DD");
  // RootTask damit Ton auch stoppt wenn MusicPlayer beendet wird
  // ctx.addRootTask({(int)(pause*0.9), Buzzer::BuzzerNoToneWrapper, self->io.buzzer, true});
  return pause;
}

int MusicPlayer::ResumeSongWrapper(TaskInterface& ctx, void* object)
{
  static_cast<MusicPlayer*>(object)->ResumeSong(ctx, object);
  return 0;
}

void MusicPlayer::ResumeSong(TaskInterface& ctx, void* object)
{
  DEBUG_PRINTLN("unschuldig");
  playing = true;
  NextNoteInSongWrapper(ctx, object);
  /*
  if (currentNote.frequency == 0) {
    io.buzzer->BuzzerNoTone();
  }
  else { 
    // man braucht keinen BuzzerNoTone, da das der PlaySongContinueWrapper
    // schon geregelt hat man spielt den Ton nur an
    io.buzzer->BuzzerPlayTone(ctx, currentNote.frequency, currentNote.durationMs, Music);
  }
  */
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

  DEBUG_PRINTLN("Vor 22DD in song");

  if (pgm_read_word_near(song.melody+currentSongTask.currentNote) == 0) {
    io.buzzer->BuzzerNoTone();
  }
  else { 
    // we only play the note for 90% of the duration, leaving 10% as a pause
    io.buzzer->BuzzerPlayTone(taskInterfaces.addRootTask, 
      pgm_read_word_near(song.melody+currentSongTask.currentNote), noteDuration * 0.9, Music);
  }

  DEBUG_PRINTLN("Nach 22DD in song");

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