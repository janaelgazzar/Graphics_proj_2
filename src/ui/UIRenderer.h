#pragma once

#include <glm/glm.hpp>

void initUI();                     // once at startup
void beginUI();                    // before any 2D drawing
void endUI();                      // after 2D drawing

void drawRect(float x, float y, float w, float h, glm::vec4 color, float highlight = 0.0f);
