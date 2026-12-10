// Button.cpp
// FROM: Project 1 Button.cpp (isHovered with mouseInRect, isClicked plays a click, face lighter + red text on hover)
// NEW: same look as the view buttons (dark face, thin outline, blue on hover) using this project's drawRect
#include <glm/glm.hpp>
#include "Button.h"
#include "UIRenderer.h"
#include "Input.h"
#include "Text.h"
#include "Colors.h"
#include "Sound.h"

const float BORDER = 1.5f;         // outline thickness (same as the view buttons)
const float TEXT_SCALE = 0.55f;    // label size
const float TEXT_DROP = 9.0f;      // moves the text down so it looks centred

bool isHovered(const Button& b) {
    return mouseInRect(b.x, b.y, b.w, b.h);           // is the mouse inside the box?
}

bool isClicked(const Button& b) {
    if (isHovered(b) && mouseClicked()) {             // over it AND the left button just went down
        playSoundEffect(SOUND_CLICK);
        return true;
    }
    return false;
}

void drawButton(const Button& b) {
    bool hover = isHovered(b);
    glm::vec4 face = hover ? glm::mix(VIEW_FACE, UI_BLUE, 0.12f) : VIEW_FACE;   // a hint of blue when hovered (Project 1: lighter)
    drawRect(b.x, b.y, b.w, b.h, hover ? UI_BLUE : VIEW_OUTLINE);           // outline = a slightly bigger box (blue on hover) ...
    drawRect(b.x, b.y, b.w - 2 * BORDER, b.h - 2 * BORDER, face);           // ... with the face on top
    float textX = b.x - textWidth(b.label, TEXT_SCALE) / 2.0f;              // centre the label
    drawText(b.label, textX, b.y - TEXT_DROP, TEXT_SCALE, hover ? UI_BLUE : WHITE);   // blue text on hover
}
