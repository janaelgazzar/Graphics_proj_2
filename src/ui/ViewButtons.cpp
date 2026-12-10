// ViewButtons.cpp
// FROM: Lab 3 main.cpp (hit test with the mouse = pointInTriangle; here the easier "inside a rectangle";
//       u_Highlight to show the hovered / active shape)
// FROM: Project 1 Button.cpp + Input.cpp mouseInRect (rectangle buttons with x, y = centre)
#include <string>
#include "ViewButtons.h"
#include "UIRenderer.h"
#include "Text.h"
#include "Colors.h"
#include "Input.h"
#include "Config.h"
#include "CameraViews.h"
#include "Sound.h"

struct ViewButton {
    const char* label;     // text on the button
    int key;               // keyboard key that presses it
    int action;            // 0 = Top, 1 = Front, 2 = Side, 3 = Perspective
};

static ViewButton buttons[4] = {
    { "Top (T)",   KEY_VIEW_TOP,   0 },
    { "Front (F)", KEY_VIEW_FRONT, 1 },
    { "Side (G)",  KEY_VIEW_SIDE,  2 },
    { "Persp (P)", KEY_VIEW_PERSP, 3 },
};

const float BTN_W = 150.0f, BTN_H = 44.0f;      // button size in pixels
const float BTN_GAP = 10.0f;                     // space between buttons

static float buttonX(int i) {                    // centre x of button i (a row in the top-right corner)
    return SCREEN_W - 4 * (BTN_W + BTN_GAP) + BTN_W / 2 + i * (BTN_W + BTN_GAP);
}
static float buttonY() {                         // centre y of all buttons
    return SCREEN_H - BTN_H / 2 - BTN_GAP;
}

static void pressButton(int action) {
    if (action == 0) setView(VIEW_TOP);
    else if (action == 1) setView(VIEW_FRONT);
    else if (action == 2) setView(VIEW_SIDE);
    else pressPerspective();                     // back to normal / swap first <-> third person
    playSoundEffect(SOUND_VIEW);
}

static bool isActive(int action) {               // is this button's view the one on now?
    if (action == 0) return currentView == VIEW_TOP;
    if (action == 1) return currentView == VIEW_FRONT;
    if (action == 2) return currentView == VIEW_SIDE;
    return currentView == VIEW_NORMAL;           // Perspective is "active" in normal navigation
}

void updateViewButtons() {
    for (int i = 0; i < 4; i++) {
        bool clicked = mouseClicked() && mouseInRect(buttonX(i), buttonY(), BTN_W, BTN_H);   // mouse on this button
        if (keyPressed(buttons[i].key) || clicked)                                          // key or click
            pressButton(buttons[i].action);
    }
}

// NEW: dark box + thin outline + blue accent, drawn as stacked rectangles (same trick as Button.cpp: a bigger box = the outline)
const float OUTLINE = 1.5f;                      // outline thickness in pixels
const float BAR_H = 4.0f;                        // height of the glowing bar under the active button

void drawViewButtons() {
    glm::vec4 accent = UI_BLUE;                                         // the one accent colour of all buttons
    for (int i = 0; i < 4; i++) {
        float x = buttonX(i), y = buttonY();
        bool hover = mouseInRect(x, y, BTN_W, BTN_H);                   // mouse over this button?
        bool active = isActive(buttons[i].action);                      // is this the view we are in?

        drawRect(x, y, BTN_W, BTN_H, hover ? accent : VIEW_OUTLINE);   // outline: bright when hovered, faint otherwise
        drawRect(x, y, BTN_W - 2 * OUTLINE, BTN_H - 2 * OUTLINE, VIEW_FACE);   // dark face on top of it
        if (active)                                                     // active view: a glowing bar along the bottom
            drawRect(x, y - BTN_H / 2 + OUTLINE + BAR_H / 2, BTN_W - 2 * OUTLINE, BAR_H, accent);

        float scale = 0.45f;                                            // text size
        float w = textWidth(buttons[i].label, scale);                   // to centre the label
        glm::vec4 textColor = active ? accent : BTN_TEXT;               // active label in the accent colour
        drawText(buttons[i].label, x - w / 2, y - 6.0f, scale, textColor);   // label centred (a bit higher: bar below)
    }
}
