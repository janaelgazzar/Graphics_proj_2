// GameTime.cpp  (not Time.cpp: on Windows that name hides the system <time.h> and breaks the build)
#define GLFW_INCLUDE_NONE        // we only need glfwGetTime, not OpenGL
#include <GLFW/glfw3.h>          // glfwGetTime()
#include "GameTime.h"

float deltaTime = 0.0f;          // the real variables (GameTime.h only says they exist)
float totalTime = 0.0f;
static float lastFrame = 0.0f;   // time of the previous frame (static = only this file sees it)

// FROM: Lab 4 Lab4Camera.cpp main() lines ~508-509 (deltaTime = currentFrame - lastFrame; lastFrame = currentFrame)
// FROM: Project 1 main.cpp (the 0.1 cap on dt)
void updateTime() {
    float now = (float)glfwGetTime();   // seconds since glfwInit
    deltaTime = now - lastFrame;        // how long the last frame took (Lab 4: currentFrame - lastFrame)
    lastFrame = now;                    // remember for next frame
    if (deltaTime > 0.1f)               // same cap as Project 1: if the window froze (dragging it),
        deltaTime = 0.1f;               // don't let the player jump forward by whole seconds
    totalTime = now;                    // total running time
}
