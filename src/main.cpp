// main.cpp: same skeleton as Project 1 main.cpp and Lab 1. Only new thing: the depth test (needed in 3D).
// FROM: Lab 1 main.cpp (glfwInit, window hints, create window, glad, glViewport)
// FROM: Project 1 main.cpp (same code with comments, OpenGL 3.3 instead of the labs' 4.3, the game loop order)
#include <glad/glad.h>           // must come before GLFW; finds the OpenGL functions on this computer
#include <GLFW/glfw3.h>          // window + keyboard
#include <iostream>              // error messages
#include "Config.h"
#include "GameTime.h"
#include "Input.h"
#include "Game.h"
#include "Sound.h"

void framebufferSizeCallback(GLFWwindow* window, int width, int height) {   // GLFW calls this when the window is resized
    glViewport(0, 0, width, height);                                         // draw on the whole new window
}

int main() {
    glfwInit();                                                      // turn GLFW on
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);                   // OpenGL 3.3 ...
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);   // ... core profile (project rule)
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);             // required on Mac
#endif

    GLFWwindow* window = glfwCreateWindow(SCREEN_W, SCREEN_H, "Project 2 - 3D World", nullptr, nullptr);   // open the window
    if (!window) {
        std::cout << "Failed to create window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);                                  // draw into this window
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback); // run the function above on resize

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {       // glad finds all OpenGL commands
        std::cout << "Failed to load GLAD" << std::endl;
        return -1;
    }

    int w, h;
    glfwGetFramebufferSize(window, &w, &h);                          // real pixel size (Mac Retina is bigger)
    glViewport(0, 0, w, h);

    // FROM: Lab 4 Lab4Camera.cpp main() and Model Loading main.cpp (glEnable(GL_DEPTH_TEST))
    glEnable(GL_DEPTH_TEST);                                         // 3D: near things hide far things

    initInput(window);                                               // start reading keys
    initGame();                                                      // shader, models, scenes

    // FROM: Project 1 main.cpp (loop: time -> input -> update -> draw -> swap -> poll)
    while (!glfwWindowShouldClose(window)) {                         // every loop = one frame
        updateTime();                                                // deltaTime for this frame
        updateInput();                                               // read keyboard + mouse
        updateGame(deltaTime);                                       // move things

        glfwGetFramebufferSize(window, &w, &h);                      // window may have been resized
        drawGame(w, h);                                              // draw everything

        glfwSwapBuffers(window);                                     // show the new frame
        glfwPollEvents();                                            // let GLFW check for key presses / closing
    }

    shutdownSound();                                                 // stop the sound system (Project 1)
    glfwTerminate();                                                 // close the window and free memory
    return 0;
}
