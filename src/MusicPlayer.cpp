#include "MusicPlayer.h"

MusicPlayer::MusicPlayer(TaskInterface ctx, byte id, IO io): ctx(ctx), io(io) 
{
  this->id = id;
  ctx.addChild({0, PlaySongContinueWrapper, this});
}

void MusicPlayer::PlaySongInit(int songIndex)
{
  playing = true;
  currentSongTask =  {
    songs[songIndex],
    0,
  };
}

void MusicPlayer::PlaySongStop()
{
  playing = false;
}

int MusicPlayer::PlaySongContinueWrapper(TaskInterface& ctx, void* object)
{
  MusicPlayer* self = static_cast<MusicPlayer*>(object);
  int pause = self->PlaySongContinue();
  ctx.addChild({(int)(pause*0.9), Buzzer::BuzzerNoToneTask, self->io.buzzer, true});
  return pause;
}


int MusicPlayer::PlaySongContinue()
{
  // wenn music nicht activ ist
  if (!playing) return -1;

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

  if (pgm_read_word_near(song.melody+currentSongTask.currentNote) == 0) {
    io.buzzer->BuzzerNoTone();
  }
  else { 
    // we only play the note for 90% of the duration, leaving 10% as a pause
    io.buzzer->BuzzerPlayTone(pgm_read_word_near(song.melody+currentSongTask.currentNote), noteDuration * 0.9);
  }

  // ich bin so dumm hab das += 2 vergessen jetzt hab ich bugs gesucht wo keine waren so lange
  currentSongTask.currentNote += 2;
  if (currentSongTask.currentNote >= song.notes * 2) currentSongTask.currentNote = 0;


  return noteDuration;
}