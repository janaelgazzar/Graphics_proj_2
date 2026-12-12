#pragma once
//clickable box with a label (pause menu uses it). same as project 1
#include <string>

struct Button {
    float x, y;            //center of el button in screen px
    float w, h;            //width we height
    std::string label;     //text on it
};

bool isHovered(const Button& b);   //mouse fo2 it? b = el button
bool isClicked(const Button& b);   //clicked this frame (plays click sound). b = el button
void drawButton(const Button& b);  //draw it between beginUI/endUI. b = el button
