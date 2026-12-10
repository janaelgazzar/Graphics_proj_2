// PauseMenu.cpp
// NOT IN THE LABS AND NOT REQUIRED BY THE PROJECT 2 BRIEF: the whole pause / sound menu is Project 1 code reused.
// FROM: Project 1 PauseMenu.cpp (dark see-through rectangle over the frozen game, "PAUSED" title, CONTINUE button)
// FROM: Project 1 SoundMenu.cpp (- / + buttons with a volume bar between, MUSIC / EFFECTS buttons whose label
//       says ON or OFF)
// NEW: both menus on one screen, and a QUIT button (Esc now pauses instead of quitting)
#include "PauseMenu.h"
#include "Button.h"
#include "UIRenderer.h"
#include "Text.h"
#include "Colors.h"
#include "Config.h"
#include "Input.h"
#include "Sound.h"

bool gamePaused = false;

static const float CENTER_X = SCREEN_W / 2.0f;    // middle of the screen

// x, y (centre), width, height, label  (same layout idea as Project 1 SoundMenu)
static Button downButton     = { CENTER_X - 150, 470, 90, 50, "-" };
static Button upButton       = { CENTER_X + 150, 470, 90, 50, "+" };
static Button musicButton    = { CENTER_X - 130, 395, 240, 55, "MUSIC: ON" };
static Button effectsButton  = { CENTER_X + 130, 395, 240, 55, "EFFECTS: ON" };
static Button continueButton = { CENTER_X, 300, 280, 60, "CONTINUE" };
static Button quitButton     = { CENTER_X, 225, 280, 60, "QUIT" };

static const float BAR_W = 160.0f, BAR_H = 20.0f;  // the volume bar between - and +

void togglePause() {
    gamePaused = !gamePaused;                      // open <-> close
}

void updatePauseMenu() {
    if (isClicked(downButton))     volumeDown();             // quieter
    if (isClicked(upButton))       volumeUp();               // louder
    if (isClicked(musicButton))    toggleMusicMute();        // music on/off
    if (isClicked(effectsButton))  toggleSoundEffectsMute(); // effects on/off
    if (isClicked(continueButton)) gamePaused = false;       // back to the game
    if (isClicked(quitButton))     requestExit();            // close the game
}

void drawPauseMenu() {
    drawRect(CENTER_X, SCREEN_H / 2.0f, SCREEN_W, SCREEN_H, glm::vec4(0.0f, 0.0f, 0.0f, 0.65f));   // darken the frozen game

    const char* title = "PAUSED";
    float scale = 1.2f;
    drawText(title, CENTER_X - textWidth(title, scale) / 2.0f, 560, scale, WHITE);   // title centred
    drawRect(CENTER_X, 545, 220, 3, UI_BLUE);                                         // NEW: thin blue line under the title

    const char* volumeLabel = "VOLUME";
    drawText(volumeLabel, CENTER_X - textWidth(volumeLabel, 0.45f) / 2.0f, 500, 0.45f, TEXT_GREY);

    // volume bar: dark background with a faint outline, blue part as wide as the volume (Project 1 SoundMenu)
    float fillW = BAR_W * getVolume();
    float barLeft = CENTER_X - BAR_W / 2.0f;
    drawRect(CENTER_X, 470, BAR_W + 3, BAR_H + 3, VIEW_OUTLINE);           // outline (a slightly bigger box, like the buttons)
    drawRect(CENTER_X, 470, BAR_W, BAR_H, VIEW_FACE);                      // dark background
    if (fillW > 0.0f)
        drawRect(barLeft + fillW / 2.0f, 470, fillW, BAR_H, UI_BLUE);      // grows from the left edge

    // the labels say what is on now (Project 1 SoundMenu)
    musicButton.label = isMusicMuted() ? "MUSIC: OFF" : "MUSIC: ON";
    effectsButton.label = isSoundEffectsMuted() ? "EFFECTS: OFF" : "EFFECTS: ON";

    drawButton(downButton);
    drawButton(upButton);
    drawButton(musicButton);
    drawButton(effectsButton);
    drawButton(continueButton);
    drawButton(quitButton);

    const char* hint = "Esc to continue";
    drawText(hint, CENTER_X - textWidth(hint, 0.4f) / 2.0f, 160, 0.4f, TEXT_GREY);
}
