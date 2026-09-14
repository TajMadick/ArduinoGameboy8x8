#include "Arduino.h"
#include "HardwareSerial.h"
#include "Music.h"

Music::Music()
{
  
}

void Music::PlaySongTaskInit(int songIndex, int buzzerPin)
{
  musicActive = true;
  currentSongTask =  {
    songs[songIndex],
    0,
    buzzerPin
  };
}

void Music::BuzzerNoTone()
{
  noTone(currentSongTask.buzzerPin);
  pinMode(currentSongTask.buzzerPin, INPUT);
}

unsigned long Music::PlaySongTaskContinue()
{
  int divider = 0;
  int noteDuration = 0;

  Song song = currentSongTask.song;
  int pin = currentSongTask.buzzerPin;

  pinMode(pin, OUTPUT);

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
    noTone(pin);
    pinMode(pin, INPUT);
  }
  else { 
    pinMode(pin, OUTPUT);
    // we only play the note for 90% of the duration, leaving 10% as a pause
    tone(pin, pgm_read_word_near(song.melody+currentSongTask.currentNote), noteDuration * 0.9);
  }

  // ich bin so dumm hab das += 2 vergessen jetzt hab ich bugs gesucht wo keine waren so lange
  currentSongTask.currentNote += 2;
  if (currentSongTask.currentNote >= song.notes * 2) currentSongTask.currentNote = 0;

  return noteDuration;
}