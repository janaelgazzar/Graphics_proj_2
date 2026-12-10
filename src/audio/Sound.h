#pragma once
// Sound.h: bonus sounds (needs 5 different ones)
// FROM: Project 1 Sound.h (same functions, including the volume / mute ones for the menu; new sound list)

// one-shot sound effects (files that don't exist yet are just silent)
enum SoundID { SOUND_STEP, SOUND_INTERACT, SOUND_WALL, SOUND_VIEW, SOUND_SCENE, SOUND_CLICK, SOUND_CURTAIN, SOUND_DOOR };

void initSound();                    // once at startup (if it fails, the game just has no sound)
void shutdownSound();                // once at the end
void playMusic();                    // starts the normal background music (hospital_bg), looping
void setHorrorMusic(bool on);        // NEW: true = swap to horror_bg, false = back to hospital_bg
void playSoundEffect(SoundID id);    // safe to call any time, even if sound failed or the file is missing

// pause menu controls (FROM: Project 1 Sound.h)
void volumeUp();                     // overall volume +10%
void volumeDown();                   // overall volume -10%
float getVolume();                   // 0..1, for the volume bar
void toggleMusicMute();              // music on <-> off (both background tracks)
void toggleSoundEffectsMute();       // effects on <-> off
bool isMusicMuted();
bool isSoundEffectsMuted();
