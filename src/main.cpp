#include <glad/glad.h>           //lazem abl GLFW. finds el opengl functions 3ala el pc
#include <GLFW/glfw3.h>          //window + keyboard
#include <iostream>              //error messages
#include "Config.h"//SCREEN_W, SCREEN_H
#include "GameTime.h"//deltaTime
#include "Input.h"//keys we mouse
#include "Game.h"//init, update, draw
#include "Sound.h"//shutdownSound
//same skeleton as project 1 we lab 1. new bas: el depth test for 3d

void framebufferSizeCallback(GLFWwindow* window, int width, int height) {   //GLFW calls it lama el window resized. window = el window, width/height = new size in px
    glViewport(0, 0, width, height);                                         //draw 3ala el whole new window
}

int main() {
    glfwInit();                                                      //turn GLFW on
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);                   //opengl 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);   //core profile (project rule) modern bas
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);             //mac needs it
#endif

    GLFWwindow* window = glfwCreateWindow(SCREEN_W, SCREEN_H, "Project 2 - 3D World", nullptr, nullptr);   //open el window 1280x720 with a title
    if (!window) {//failed
        std::cout << "Failed to create window" << std::endl;
        glfwTerminate();//close GLFW
        return -1;//end with error
    }
    glfwMakeContextCurrent(window);                                  //draw into this window
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback); //run el function fo2 on resize

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {       //glad finds kol el opengl commands
        std::cout << "Failed to load GLAD" << std::endl;
        return -1;
    }

    int w, h;//window size in px
    glfwGetFramebufferSize(window, &w, &h);                          //real px size (mac retina bigger)
    glViewport(0, 0, w, h);//draw 3ala el whole window

    glEnable(GL_DEPTH_TEST);                                         //3d: near things hide far things (lab 4)

    initInput(window);                                               //start reading keys
    initGame();                                                      //shader, models, rooms

    //loop: time -> input -> update -> draw -> swap -> poll
    while (!glfwWindowShouldClose(window)) {                         //kol loop = 1 frame. stops lama el window closes
        updateTime();                                                //deltaTime of this frame
        updateInput();                                               //read keyboard + mouse
        updateGame(deltaTime);                                       //move things

        glfwGetFramebufferSize(window, &w, &h);                      //window may have been resized
        drawGame(w, h);                                              //draw kol 7aga

        glfwSwapBuffers(window);                                     //show el new frame (we draw in a back buffer then swap)
        glfwPollEvents();                                            //GLFW checks keys / closing
    }

    shutdownSound();                                                 //stop el sound system
    glfwTerminate();                                                 //close el window we free memory
    return 0;//ended normally
}
