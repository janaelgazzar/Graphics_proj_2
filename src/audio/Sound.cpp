#define MINIAUDIO_IMPLEMENTATION      //miniaudio's code is compiled HENA once bas
#include "miniaudio.h"
#include "Sound.h"
//project 1 sound (miniaudio). new: 2 bg tracks (normal + horror) we "loaded" checks so a missing file cant crash

static ma_engine engine;              //el sound system: mixes sounds we talks to el speakers
static ma_sound normalMusic;          //hospital_bg plays normally
static ma_sound horrorMusic;          //horror_bg plays instead while horror on
static ma_sound_group soundEffects;   //kol el effects together (one volume for all)
static bool ready = false;            //true law el engine started
static bool normalLoaded = false;     //true law hospital_bg.mp3 was found
static bool horrorLoaded = false;     //true law horror_bg.mp3 was found

static float volume = 0.7f;           //overall volume 0..1 scales kol 7aga
static bool musicMuted = false;       //menu: music off?
static bool soundEffectsMuted = false;//menu: effects off?
const float NORMAL_MUSIC_VOLUME = 0.4f;   //music a2al men el effects
const float HORROR_MUSIC_VOLUME = 0.5f;

//one file per SoundID same order as el enum (assets/sounds/)
//files msh added are just silent. add them with these names we they work
static const char* soundFiles[] = {
    ASSET_DIR "sounds/footstep.mp3",       //SOUND_STEP walking (file msh added)
    ASSET_DIR "sounds/interact.mp3",       //SOUND_INTERACT pressing E (file msh added)
    ASSET_DIR "sounds/out_of_bounds.mp3",  //SOUND_WALL hitting a wall
    ASSET_DIR "sounds/view.mp3",           //SOUND_VIEW view button (file msh added)
    ASSET_DIR "sounds/scene.mp3",          //SOUND_SCENE switching rooms (file msh added)
    ASSET_DIR "sounds/click.mp3",          //SOUND_CLICK pause menu buttons (file msh added)
    ASSET_DIR "sounds/curtain.mp3",        //SOUND_CURTAIN room 2 privacy screen
    ASSET_DIR "sounds/door_opening.mp3",   //SOUND_DOOR room 1 door
};

//loads one looping bg track. path = el file, sound = where to load it. returns true law found
static bool loadMusic(const char* path, ma_sound* sound) {
    if (ma_sound_init_from_file(&engine, path, MA_SOUND_FLAG_STREAM, NULL, NULL, sound) != MA_SUCCESS)//stream = reads it bit by bit msh kolo at once
        return false;                                  //missing file: no music no crash
    ma_sound_set_looping(sound, MA_TRUE);              //repeats forever
    return true;
}

//puts el volume we mute settings on kol 7aga (called after any change)
static void applyVolumes() {
    if (!ready) return;//no engine
    ma_engine_set_volume(&engine, volume);                                                       //overall
    if (normalLoaded) ma_sound_set_volume(&normalMusic, musicMuted ? 0.0f : NORMAL_MUSIC_VOLUME); //music tracks. muted = 0
    if (horrorLoaded) ma_sound_set_volume(&horrorMusic, musicMuted ? 0.0f : HORROR_MUSIC_VOLUME);
    ma_sound_group_set_volume(&soundEffects, soundEffectsMuted ? 0.0f : 1.0f);                   //effects. muted = 0
}

void initSound() {
    if (ma_engine_init(NULL, &engine) != MA_SUCCESS)    //NULL = default settings. law audio fails el game still runs
        return;
    ready = true;//engine works
    ma_sound_group_init(&engine, 0, NULL, &soundEffects);                       //group lel effects
    normalLoaded = loadMusic(ASSET_DIR "sounds/hospital_bg.mp3", &normalMusic);
    horrorLoaded = loadMusic(ASSET_DIR "sounds/horror_bg.mp3", &horrorMusic);
    applyVolumes();                                                             //starting volumes
}

void shutdownSound() {
    if (!ready) return;//nothing started
    if (normalLoaded) ma_sound_uninit(&normalMusic);//free el music
    if (horrorLoaded) ma_sound_uninit(&horrorMusic);
    ma_sound_group_uninit(&soundEffects);//free el group
    ma_engine_uninit(&engine);//stop el engine
}

void playMusic() {
    if (ready && normalLoaded) ma_sound_start(&normalMusic);   //only law el file was found
}

void setHorrorMusic(bool on) {//on = horror on or off
    if (!ready) return;
    if (on) {
        if (normalLoaded) ma_sound_stop(&normalMusic);          //pause el hospital music
        if (horrorLoaded) {
            ma_sound_seek_to_pcm_frame(&horrorMusic, 0);        //horror track men el awel
            ma_sound_start(&horrorMusic);
        }
    } else {
        if (horrorLoaded) ma_sound_stop(&horrorMusic);          //stop el horror music
        if (normalLoaded) ma_sound_start(&normalMusic);         //hospital music continues men where it paused
    }
}

void playSoundEffect(SoundID id) {//id = which sound
    if (!ready) return;
    ma_engine_play_sound(&engine, soundFiles[id], &soundEffects);   //play once we forget. missing file = silence
}

//pause menu controls
void volumeUp() {
    volume += 0.1f;//+10%
    if (volume > 1.0f) volume = 1.0f;                  //max is 1
    applyVolumes();
}

void volumeDown() {
    volume -= 0.1f;//-10%
    if (volume < 0.0f) volume = 0.0f;                  //min is 0 (silent)
    applyVolumes();
}

float getVolume() { return volume; }//lel volume bar

void toggleMusicMute() {
    musicMuted = !musicMuted;//on <-> off
    applyVolumes();
}

void toggleSoundEffectsMute() {
    soundEffectsMuted = !soundEffectsMuted;//on <-> off
    applyVolumes();
}

bool isMusicMuted() { return musicMuted; }
bool isSoundEffectsMuted() { return soundEffectsMuted; }
