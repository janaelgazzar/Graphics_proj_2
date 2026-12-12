#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include "Input.h"
#include "Config.h"              

static GLFWwindow* inputWindow = nullptr;//the window we read keys from

static bool keyNow[GLFW_KEY_LAST + 1] = {};//an array with one bool per key: true if the key is down this frame
static bool keyBefore[GLFW_KEY_LAST + 1] = {};//the same for the previous frame

static bool leftNow = false, leftBefore = false;//left mouse button now / last frame
static glm::vec2 mouse(0.0f, 0.0f);//mouse position

void initInput(GLFWwindow* window) {
    inputWindow = window;//remember the window
}

void updateInput() {
    if (!inputWindow) return;

    for (int key = GLFW_KEY_SPACE; key <= GLFW_KEY_LAST; ++key) {//for every key we care about
        keyBefore[key] = keyNow[key];//remember the previous state
        keyNow[key] = glfwGetKey(inputWindow, key) == GLFW_PRESS;//true if the key is down this frame
    }

    leftBefore = leftNow;//remember the previous state
    leftNow = glfwGetMouseButton(inputWindow, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;//true if the left mouse button is down this frame

    double cx, cy;
    glfwGetCursorPos(inputWindow, &cx, &cy);//get the mouse position in pixels relative to the window's top-left corner
    int winW, winH;
    glfwGetWindowSize(inputWindow, &winW, &winH);//get the window size in pixels
    if (winW > 0 && winH > 0) {//avoid divide by zero
        mouse.x = (float)cx * SCREEN_W / winW;//convert to pixels relative to the bottom-left corner of the window
        mouse.y = SCREEN_H - (float)cy * SCREEN_H / winH;
    }
}

bool keyPressed(int key) {
    if (key < 0 || key > GLFW_KEY_LAST) return false;  
    return keyNow[key] && !keyBefore[key];//down now but not last frame = just pressed
}

bool keyHeld(int key) {
    if (key < 0 || key > GLFW_KEY_LAST) return false;
    return keyNow[key]; 
}

glm::vec2 mousePos() { return mouse; }
bool mouseClicked() { return leftNow && !leftBefore; }//down now but not last frame = just clicked

bool mouseInRect(float x, float y, float w, float h) {  
    glm::vec2 m = mousePos();
    return m.x >= x - w / 2 && m.x <= x + w / 2 && m.y >= y - h / 2 && m.y <= y + h / 2;//mouse inside the rectangle centered at (x,y) with width w and height h
}

void requestExit() {//tell the main loop to stop and exit the program
    if (inputWindow) glfwSetWindowShouldClose(inputWindow, true);
}
