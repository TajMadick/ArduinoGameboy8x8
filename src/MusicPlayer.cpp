#include "Arduino.h"
#include "HardwareSerial.h"
#include "MusicPlayer.h"

MusicPlayer::MusicPlayer(int pin)
{
  buzzerPin = pin;
}

void MusicPlayer::PlaySongInit(int songIndex)
{
  active = true;
  currentSongTask =  {
    songs[songIndex],
    0,
  };
}

void MusicPlayer::PlaySongStop()
{
  active = false;
}

int MusicPlayer::BuzzerNoToneWrapper(TaskInterface& ctx, void* object)
{
  // currently unused - silencing compiler
  (void)ctx;

  static_cast<MusicPlayer*>(object)->BuzzerNoTone();
  return -1;
}

void MusicPlayer::BuzzerNoTone()
{
  noTone(buzzerPin);
  pinMode(buzzerPin, INPUT);
}

int MusicPlayer::PlaySongContinueWrapper(TaskInterface& ctx, void* object)
{
  int pause = static_cast<MusicPlayer*>(object)->PlaySongContinue();
  ctx.addChild({(int)(pause*0.9), BuzzerNoToneWrapper, object, true});
  return pause;
}


int MusicPlayer::PlaySongContinue()
{
  // Sicherheitsnetz
  if (!active) return 0;

  int divider = 0;
  int noteDuration = 0;

  Song song = currentSongTask.song;

  pinMode(buzzerPin, OUTPUT);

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
    noTone(buzzerPin);
    pinMode(buzzerPin, INPUT);
  }
  else { 
    pinMode(buzzerPin, OUTPUT);
    // we only play the note for 90% of the duration, leaving 10% as a pause
    tone(buzzerPin, pgm_read_word_near(song.melody+currentSongTask.currentNote), noteDuration * 0.9);
  }

  // ich bin so dumm hab das += 2 vergessen jetzt hab ich bugs gesucht wo keine waren so lange
  currentSongTask.currentNote += 2;
  if (currentSongTask.currentNote >= song.notes * 2) currentSongTask.currentNote = 0;

  return noteDuration;
}