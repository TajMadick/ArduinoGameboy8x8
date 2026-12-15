#include "SoundEffectPlayer.h"

SoundEffectPlayer::SoundEffectPlayer(Interfaces taskInterfaces, IO io, MusicPlayer* musicPlayer): 
  TaskGroup(taskInterfaces, TG_TPYE::SOUNDEFFECTPLAYER), io(io), musicPlayer(musicPlayer)
{}

void SoundEffectPlayer::warningSound()
{
  musicPlayer->StopSong();
  io.buzzer->BuzzerPlayTone(taskInterfaces.addRootTask, BUZZER_WARNING_FREQUENCY, BUZZER_WARNING_DURATION, Sound);
  // kurz nach dem Warning Sound Musik weiterspielen lassen
  addChild({BUZZER_WARNING_DURATION + 150, musicPlayer->ResumeSongWrapper, musicPlayer, true});
}

void SoundEffectPlayer::successSound()
{
  musicPlayer->StopSong();
  io.buzzer->BuzzerPlayTone(taskInterfaces.addRootTask, BUZZER_SUCCESS_FREQUENCY, BUZZER_WARNING_DURATION, Sound);
  // kurz nach dem Success Sound Musik weiterspielen lassen
  addChild({BUZZER_SUCCESS_DURATION + 150, musicPlayer->ResumeSongWrapper, musicPlayer, true});
}