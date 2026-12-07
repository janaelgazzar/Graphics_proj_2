#pragma once
// UIRenderer.h: flat 2D drawing on top of the 3D world, in screen pixels (0,0 = bottom-left, like Project 1)
#include <glm/glm.hpp>

void initUI();                     // once at startup: shader + square
void beginUI();                    // before any 2D drawing: depth test off, blending on
void endUI();                      // after 2D drawing: back to 3D settings
// x, y = CENTRE of the rectangle (same as Project 1 drawRect); highlight 0..1 mixes towards yellow
void drawRect(float x, float y, float w, float h, glm::vec4 color, float highlight = 0.0f);
