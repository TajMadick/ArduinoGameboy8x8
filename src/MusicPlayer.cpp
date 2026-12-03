#include "MusicPlayer.h"

MusicPlayer::MusicPlayer(TaskInterface ctx, IO io): ctx(ctx), io(io) 
{
  ctx.addChild({0, NextNoteInSongWrapper, this});
}

void MusicPlayer::LoadRecord(int songIndex)
{
  state = RECORD_LOADED;
  playing = true;
  currentSongTask =  {
    songs[songIndex],
    0,
  };
}

void MusicPlayer::StopSong()
{
  playing = false;
}

int MusicPlayer::NextNoteInSongWrapper(TaskInterface& ctx, void* object)
{
  MusicPlayer* self = static_cast<MusicPlayer*>(object);
  int pause = self->NextNoteInSong();
  ctx.addChild({(int)(pause*0.9), Buzzer::BuzzerNoToneWrapper, self->io.buzzer, true});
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
  // wenn music nicht activ ist
  if (state == EMPTY || !playing) return 0;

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

  if (pgm_read_word_near(song.melody+currentSongTask.currentNote) == 0) {
    io.buzzer->BuzzerNoTone();
  }
  else { 
    // we only play the note for 90% of the duration, leaving 10% as a pause
    io.buzzer->BuzzerPlayTone(ctx, pgm_read_word_near(song.melody+currentSongTask.currentNote), noteDuration * 0.9, Music);
  }

  // ich bin so dumm hab das += 2 vergessen jetzt hab ich bugs gesucht wo keine waren so lange
  currentSongTask.currentNote += 2;
  if (currentSongTask.currentNote >= song.notes * 2) currentSongTask.currentNote = 0;


  return noteDuration;
}