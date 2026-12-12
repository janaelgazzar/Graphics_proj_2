#pragma once
//bonus sounds (needs 5 different ones). same functions as project 1

//one shot sound effects (law el file msh mawgood its just silent)
enum SoundID { SOUND_STEP, SOUND_INTERACT, SOUND_WALL, SOUND_VIEW, SOUND_SCENE, SOUND_CLICK, SOUND_CURTAIN, SOUND_DOOR };

void initSound();                    //once at start (law failed el game just has no sound)
void shutdownSound();                //once at el end
void playMusic();                    //starts el normal bg music (hospital_bg) looping
void setHorrorMusic(bool on);        //on = true swap to horror_bg, false = back to hospital_bg
void playSoundEffect(SoundID id);    //id = which sound. safe any time even law sound failed or file missing

//pause menu controls
void volumeUp();                     //overall volume +10%
void volumeDown();                   //overall volume -10%
float getVolume();                   //0..1 lel volume bar
void toggleMusicMute();              //music on <-> off (both bg tracks)
void toggleSoundEffectsMute();       //effects on <-> off
bool isMusicMuted();//true = music off
bool isSoundEffectsMuted();//true = effects off
