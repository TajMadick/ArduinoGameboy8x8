#include "Music.h"

Music::Music()
{
  
}

void Music::PlaySong(int songIndex, int buzzerPin)
{
  int divider = 0;
  int noteDuration = 0;

  Song song = songs[songIndex];

  // iterate over the notes of the melody. 
  // Remember, the array is twice the number of notes (notes + durations)
  for (int thisNote = 0; thisNote < song.notes * 2; thisNote = thisNote + 2) {
    // calculates the duration of each note
    divider = pgm_read_word_near(song.melody+thisNote + 1);
    if (divider > 0) {
      // regular note, just proceed
      noteDuration = (song.wholenote) / divider;
    } else if (divider < 0) {
      // dotted notes are represented with negative durations!!
      noteDuration = (song.wholenote) / abs(divider);
      noteDuration *= 1.5; // increases the duration in half for dotted notes
    }

    // we only play the note for 90% of the duration, leaving 10% as a pause
    tone(buzzerPin, pgm_read_word_near(song.melody+thisNote), noteDuration * 0.9);

    // Wait for the specief duration before playing the next note.
    delay(noteDuration);

    // stop the waveform generation before the next note.
    noTone(buzzerPin);
  }

  pinMode(buzzerPin, INPUT);
}