// Input.cpp
// FROM: Project 1 Input.cpp (whole file: keyNow/keyBefore arrays, keyPressed, keyHeld, mouse flip)
// NOT IN LAB 3: Lab 3 reads one-press keys with a key callback (glfwSetKeyCallback). We follow Lab 4 / Project 1
// instead: ask glfwGetKey every frame and compare with the last frame, which gives both "held" and "just pressed".
// FROM: Lab 3 main.cpp processInput / Lab 4 processInput (asking glfwGetKey(window, key) == GLFW_PRESS every frame)
#define GLFW_INCLUDE_NONE        // we only need GLFW functions, not OpenGL
#include <GLFW/glfw3.h>
#include "Input.h"
#include "Config.h"              // SCREEN_W / SCREEN_H for the mouse conversion

static GLFWwindow* inputWindow = nullptr;          // the window we read keys from

static bool keyNow[GLFW_KEY_LAST + 1] = {};        // one true/false per key for THIS frame (true = down)
static bool keyBefore[GLFW_KEY_LAST + 1] = {};     // same, for the PREVIOUS frame

static bool leftNow = false, leftBefore = false;   // left mouse button now / last frame
static glm::vec2 mouse(0.0f, 0.0f);                // mouse x, y in game pixels

void initInput(GLFWwindow* window) {
    inputWindow = window;                          // remember the window
}

void updateInput() {                               // runs once every frame
    if (!inputWindow) return;

    for (int key = GLFW_KEY_SPACE; key <= GLFW_KEY_LAST; ++key) {   // every key code from 32 to the last one
        keyBefore[key] = keyNow[key];                                // last frame's value
        keyNow[key] = glfwGetKey(inputWindow, key) == GLFW_PRESS;    // is it down right now?
    }

    leftBefore = leftNow;                                                        // same idea for the mouse
    leftNow = glfwGetMouseButton(inputWindow, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

    double cx, cy;
    glfwGetCursorPos(inputWindow, &cx, &cy);       // cursor in window pixels, (0,0) = top-left
    int winW, winH;
    glfwGetWindowSize(inputWindow, &winW, &winH);  // window size (it may have been resized)
    if (winW > 0 && winH > 0) {
        mouse.x = (float)cx * SCREEN_W / winW;                // scale to game pixels
        mouse.y = SCREEN_H - (float)cy * SCREEN_H / winH;     // flip so (0,0) is bottom-left like Project 1
    }
}

bool keyPressed(int key) {
    if (key < 0 || key > GLFW_KEY_LAST) return false;   // ignore bad key codes
    return keyNow[key] && !keyBefore[key];              // down now but not last frame = just pressed
}

bool keyHeld(int key) {
    if (key < 0 || key > GLFW_KEY_LAST) return false;
    return keyNow[key];                                 // down now
}

glm::vec2 mousePos() { return mouse; }
bool mouseClicked() { return leftNow && !leftBefore; }  // down now but not last frame

bool mouseInRect(float x, float y, float w, float h) {  // box given by its centre and size
    glm::vec2 m = mousePos();
    return m.x >= x - w / 2 && m.x <= x + w / 2 && m.y >= y - h / 2 && m.y <= y + h / 2;
}

void requestExit() {
    if (inputWindow) glfwSetWindowShouldClose(inputWindow, true);   // main's loop sees this and stops
}
