#pragma once
// Text.h
// FROM: Project 1 Text.h (same three functions)
#include <string>
#include <glm/glm.hpp>

void initText(const char* fontPath, int pixelSize);   // load the font once at startup
void drawText(const std::string& text, float x, float y, float scale, glm::vec4 color);   // x, y = bottom-left of the text
float textWidth(const std::string& text, float scale);   // how wide a word will be (to centre it)
