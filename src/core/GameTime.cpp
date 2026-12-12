#define GLFW_INCLUDE_NONE        //we need glfwGetTime bas msh opengl
#include <GLFW/glfw3.h>          //glfwGetTime()
#include "GameTime.h"

float deltaTime = 0.0f;          //el real variables (.h bas says they exist)
float totalTime = 0.0f;
static float lastFrame = 0.0f;   //time of el previous frame. static = this file bas

void updateTime() {//lab 4: deltaTime = currentFrame - lastFrame
    float now = (float)glfwGetTime();   //sec since glfwInit
    deltaTime = now - lastFrame;        //how long el last frame took
    lastFrame = now;                    //remember lel frame el gaya
    if (deltaTime > 0.1f)               //law el window froze (dragging it)
        deltaTime = 0.1f;               //max 0.1 so el player doesnt jump forward
    totalTime = now;                    //total running time
}
