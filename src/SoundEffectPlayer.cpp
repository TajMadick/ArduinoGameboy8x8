#include "SoundEffectPlayer.h"

SoundEffectPlayer::SoundEffectPlayer(TaskInterface ctx, IO io, MusicPlayer* musicPlayer): 
  ctx(ctx), io(io), musicPlayer(musicPlayer)
{}

void SoundEffectPlayer::warningSound()
{
  musicPlayer->StopSong();
  io.buzzer->BuzzerPlayTone(ctx, BUZZER_WARNING_FREQUENCY, BUZZER_WARNING_DURATION, Sound);
  // kurz nach dem Warning Sound Musik weiterspielen lassen
  ctx.addChild({BUZZER_WARNING_DURATION + 150, musicPlayer->ResumeSongWrapper, musicPlayer, true});
}