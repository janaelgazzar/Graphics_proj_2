#pragma once
#include <glm/glm.hpp>

struct GLFWwindow;                    
void initInput(GLFWwindow* window);   
void updateInput();                   

bool keyPressed(int key);             
bool keyHeld(int key);               

glm::vec2 mousePos();                 
bool mouseClicked();                 
bool mouseInRect(float x, float y, float w, float h);   

void requestExit();                   
