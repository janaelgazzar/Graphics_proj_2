#include <glm/glm.hpp>
#include "Button.h"
#include "UIRenderer.h"//drawRect
#include "Input.h"//mouse
#include "Text.h"//drawText
#include "Colors.h"
#include "Sound.h"//click sound
//same look as el view buttons: dark face, thin outline, blue on hover

const float BORDER = 1.5f;         //outline thickness
const float TEXT_SCALE = 0.55f;    //label size
const float TEXT_DROP = 9.0f;      //moves el text down so it looks centred

bool isHovered(const Button& b) {//b = el button
    return mouseInRect(b.x, b.y, b.w, b.h);           //mouse gowa el box?
}

bool isClicked(const Button& b) {//b = el button
    if (isHovered(b) && mouseClicked()) {             //fo2 it AND left click just went down
        playSoundEffect(SOUND_CLICK);//click sound
        return true;
    }
    return false;//not clicked
}

void drawButton(const Button& b) {//b = el button
    bool hover = isHovered(b);//mouse fo2 it?
    glm::vec4 face = hover ? glm::mix(VIEW_FACE, UI_BLUE, 0.12f) : VIEW_FACE;   //12% blue lama hovered
    drawRect(b.x, b.y, b.w, b.h, hover ? UI_BLUE : VIEW_OUTLINE);           //outline = bigger box (blue on hover)
    drawRect(b.x, b.y, b.w - 2 * BORDER, b.h - 2 * BORDER, face);           //face on top so el outline shows bas 3al edges
    float textX = b.x - textWidth(b.label, TEXT_SCALE) / 2.0f;              //centre el label: x - width/2
    drawText(b.label, textX, b.y - TEXT_DROP, TEXT_SCALE, hover ? UI_BLUE : WHITE);   //blue text on hover
}
