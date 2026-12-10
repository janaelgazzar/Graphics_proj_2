// Sound.cpp
// FROM: Project 1 Sound.cpp (miniaudio engine, looping music with ma_sound_set_looping, sound effect group,
//       volumeUp / volumeDown / mute functions)
// NEW: two background tracks (normal + horror) swapped by setHorrorMusic, and "loaded" checks
//      so a missing file can't crash ma_sound_start
#define MINIAUDIO_IMPLEMENTATION      // miniaudio's code is compiled HERE, once
#include "miniaudio.h"
#include "Sound.h"

static ma_engine engine;              // the sound system: mixes sounds and talks to the speakers
static ma_sound normalMusic;          // hospital_bg: plays normally
static ma_sound horrorMusic;          // horror_bg: plays instead while horror mode is on
static ma_sound_group soundEffects;   // all effects together (one volume for all)
static bool ready = false;            // true if the engine started
static bool normalLoaded = false;     // true if hospital_bg.mp3 was found
static bool horrorLoaded = false;     // true if horror_bg.mp3 was found

static float volume = 0.7f;           // overall volume 0..1 (Project 1: scales everything together)
static bool musicMuted = false;       // menu: music off?
static bool soundEffectsMuted = false;// menu: effects off?
const float NORMAL_MUSIC_VOLUME = 0.4f;   // music quieter than the effects
const float HORROR_MUSIC_VOLUME = 0.5f;

// one file per SoundID, in the same order as the enum (assets/sounds/).
// Files that are not added yet are just silent; add them with these names and they start working.
static const char* soundFiles[] = {
    ASSET_DIR "sounds/footstep.mp3",       // SOUND_STEP: walking              (file not added yet)
    ASSET_DIR "sounds/interact.mp3",       // SOUND_INTERACT: pressing E       (file not added yet)
    ASSET_DIR "sounds/out_of_bounds.mp3",  // SOUND_WALL: hitting a boundary
    ASSET_DIR "sounds/view.mp3",           // SOUND_VIEW: a camera view button (file not added yet)
    ASSET_DIR "sounds/scene.mp3",          // SOUND_SCENE: switching rooms     (file not added yet)
    ASSET_DIR "sounds/click.mp3",          // SOUND_CLICK: pause menu buttons  (file not added yet)
    ASSET_DIR "sounds/curtain.mp3",        // SOUND_CURTAIN: room 2 privacy screen sliding
    ASSET_DIR "sounds/door_opening.mp3",   // SOUND_DOOR: room 1 door swinging open
};

// loads one looping background track; returns true if the file was found (Project 1 music code, made reusable)
static bool loadMusic(const char* path, ma_sound* sound) {
    if (ma_sound_init_from_file(&engine, path, MA_SOUND_FLAG_STREAM, NULL, NULL, sound) != MA_SUCCESS)
        return false;                                  // missing file: no music, no crash
    ma_sound_set_looping(sound, MA_TRUE);              // repeats forever
    return true;
}

// puts the current volume / mute settings on everything (called after any change)
static void applyVolumes() {
    if (!ready) return;
    ma_engine_set_volume(&engine, volume);                                                       // overall
    if (normalLoaded) ma_sound_set_volume(&normalMusic, musicMuted ? 0.0f : NORMAL_MUSIC_VOLUME); // music tracks
    if (horrorLoaded) ma_sound_set_volume(&horrorMusic, musicMuted ? 0.0f : HORROR_MUSIC_VOLUME);
    ma_sound_group_set_volume(&soundEffects, soundEffectsMuted ? 0.0f : 1.0f);                   // effects
}

void initSound() {
    if (ma_engine_init(NULL, &engine) != MA_SUCCESS)    // NULL = default settings; if audio fails the game still runs
        return;
    ready = true;
    ma_sound_group_init(&engine, 0, NULL, &soundEffects);                       // group for the effects
    normalLoaded = loadMusic(ASSET_DIR "sounds/hospital_bg.mp3", &normalMusic);
    horrorLoaded = loadMusic(ASSET_DIR "sounds/horror_bg.mp3", &horrorMusic);
    applyVolumes();                                                             // starting volumes
}

void shutdownSound() {
    if (!ready) return;
    if (normalLoaded) ma_sound_uninit(&normalMusic);
    if (horrorLoaded) ma_sound_uninit(&horrorMusic);
    ma_sound_group_uninit(&soundEffects);
    ma_engine_uninit(&engine);
}

void playMusic() {
    if (ready && normalLoaded) ma_sound_start(&normalMusic);   // only if the file was found
}

void setHorrorMusic(bool on) {
    if (!ready) return;
    if (on) {
        if (normalLoaded) ma_sound_stop(&normalMusic);          // pause the hospital music
        if (horrorLoaded) {
            ma_sound_seek_to_pcm_frame(&horrorMusic, 0);        // horror track from the beginning
            ma_sound_start(&horrorMusic);
        }
    } else {
        if (horrorLoaded) ma_sound_stop(&horrorMusic);          // stop the horror music
        if (normalLoaded) ma_sound_start(&normalMusic);         // hospital music continues where it paused
    }
}

void playSoundEffect(SoundID id) {
    if (!ready) return;
    ma_engine_play_sound(&engine, soundFiles[id], &soundEffects);   // fire and forget; missing file = silence
}

// ---- pause menu controls (FROM: Project 1 Sound.cpp) ----
void volumeUp() {
    volume += 0.1f;
    if (volume > 1.0f) volume = 1.0f;                  // max is 1
    applyVolumes();
}

void volumeDown() {
    volume -= 0.1f;
    if (volume < 0.0f) volume = 0.0f;                  // min is 0 (silent)
    applyVolumes();
}

float getVolume() { return volume; }

void toggleMusicMute() {
    musicMuted = !musicMuted;
    applyVolumes();
}

void toggleSoundEffectsMute() {
    soundEffectsMuted = !soundEffectsMuted;
    applyVolumes();
}

bool isMusicMuted() { return musicMuted; }
bool isSoundEffectsMuted() { return soundEffectsMuted; }
