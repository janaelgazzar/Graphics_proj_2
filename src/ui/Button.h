#pragma once
// Button.h: a clickable box with a label (used by the pause menu)
// FROM: Project 1 Button.h (same struct and functions)
#include <string>

struct Button {
    float x, y;            // centre of the button in screen pixels
    float w, h;            // size
    std::string label;     // text on it
};

bool isHovered(const Button& b);   // mouse is over it
bool isClicked(const Button& b);   // clicked this frame (plays the click sound)
void drawButton(const Button& b);  // inside beginUI() / endUI()
