#pragma once
// Input.h: same as Project 1. keyHeld = is it down now (walking), keyPressed = did it go down THIS frame (one-shot keys)
#include <glm/glm.hpp>

struct GLFWwindow;                    // "a GLFWwindow exists", so we don't include GLFW in every file
void initInput(GLFWwindow* window);   // call once after creating the window
void updateInput();                   // call once every frame, before the game reads keys

bool keyPressed(int key);             // true only on the first frame the key goes down (E, 1/2, H, T/F/G/P)
bool keyHeld(int key);                // true every frame while the key is down (W/A/S/D, arrows)

glm::vec2 mousePos();                 // mouse position in game pixels, (0,0) = bottom-left like Project 1
bool mouseClicked();                  // left button went down this frame
bool mouseInRect(float x, float y, float w, float h);   // is the mouse inside a box (x,y = centre)

void requestExit();                   // closes the game (Esc)
