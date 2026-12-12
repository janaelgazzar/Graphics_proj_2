#include "PauseMenu.h"
#include "Button.h"
#include "UIRenderer.h"//drawRect
#include "Text.h"//drawText
#include "Colors.h"
#include "Config.h"//SCREEN_W, SCREEN_H
#include "Input.h"//requestExit
#include "Sound.h"//volume we mute
//project 1 pause menu + sound menu in one screen, plus quit (esc pauses msh quits)

bool gamePaused = false;//start not paused

static const float CENTER_X = SCREEN_W / 2.0f;    //middle of el screen

//x, y (center), width, height, label
static Button downButton     = { CENTER_X - 150, 470, 90, 50, "-" };//left of el bar
static Button upButton       = { CENTER_X + 150, 470, 90, 50, "+" };//right of el bar
static Button musicButton    = { CENTER_X - 130, 395, 240, 55, "MUSIC: ON" };
static Button effectsButton  = { CENTER_X + 130, 395, 240, 55, "EFFECTS: ON" };
static Button continueButton = { CENTER_X, 300, 280, 60, "CONTINUE" };
static Button quitButton     = { CENTER_X, 225, 280, 60, "QUIT" };

static const float BAR_W = 160.0f, BAR_H = 20.0f;  //el volume bar between - and +

void togglePause() {
    gamePaused = !gamePaused;                      //open <-> close
}

void updatePauseMenu() {
    if (isClicked(downButton))     volumeDown();             //quieter
    if (isClicked(upButton))       volumeUp();               //louder
    if (isClicked(musicButton))    toggleMusicMute();        //music on/off
    if (isClicked(effectsButton))  toggleSoundEffectsMute(); //effects on/off
    if (isClicked(continueButton)) gamePaused = false;       //back to el game
    if (isClicked(quitButton))     requestExit();            //close el game
}

void drawPauseMenu() {
    drawRect(CENTER_X, SCREEN_H / 2.0f, SCREEN_W, SCREEN_H, glm::vec4(0.0f, 0.0f, 0.0f, 0.65f));   //black 65% over el whole screen so el game darker

    const char* title = "PAUSED";
    float scale = 1.2f;//big text
    drawText(title, CENTER_X - textWidth(title, scale) / 2.0f, 560, scale, WHITE);   //title centred
    drawRect(CENTER_X, 545, 220, 3, UI_BLUE);                                         //thin blue line ta7t el title

    const char* volumeLabel = "VOLUME";
    drawText(volumeLabel, CENTER_X - textWidth(volumeLabel, 0.45f) / 2.0f, 500, 0.45f, TEXT_GREY);//centred fo2 el bar

    //volume bar: dark bg, faint outline, blue part as wide as el volume
    float fillW = BAR_W * getVolume();//volume 0..1 * bar width
    float barLeft = CENTER_X - BAR_W / 2.0f;//left edge of el bar
    drawRect(CENTER_X, 470, BAR_W + 3, BAR_H + 3, VIEW_OUTLINE);           //outline (bigger box)
    drawRect(CENTER_X, 470, BAR_W, BAR_H, VIEW_FACE);                      //dark bg
    if (fillW > 0.0f)//volume msh 0
        drawRect(barLeft + fillW / 2.0f, 470, fillW, BAR_H, UI_BLUE);      //grows men el left edge (center = left + half width)

    //labels say what is on now
    musicButton.label = isMusicMuted() ? "MUSIC: OFF" : "MUSIC: ON";
    effectsButton.label = isSoundEffectsMuted() ? "EFFECTS: OFF" : "EFFECTS: ON";

    drawButton(downButton);//draw kol button
    drawButton(upButton);
    drawButton(musicButton);
    drawButton(effectsButton);
    drawButton(continueButton);
    drawButton(quitButton);

    const char* hint = "Esc to continue";
    drawText(hint, CENTER_X - textWidth(hint, 0.4f) / 2.0f, 160, 0.4f, TEXT_GREY);//small hint ta7t
}
